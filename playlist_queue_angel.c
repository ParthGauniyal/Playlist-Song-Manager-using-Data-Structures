#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
  #include <direct.h>
  #include <windows.h>
  #include <mmsystem.h>
  #pragma comment(lib, "winmm.lib")
  #define GetCwd _getcwd
  #ifndef PATH_MAX
    #define PATH_MAX 260
  #endif
#else
  #include <unistd.h>
  #define GetCwd getcwd
  #define PATH_MAX 260
#endif
extern char logged_in_user[];

struct PlaylistNode {
    char song[600];
    struct PlaylistNode *next;
    struct PlaylistNode *prev;
};
static struct PlaylistNode *front = NULL, *rear = NULL;
static struct PlaylistNode *currentSong = NULL;
static char playlist_file[400] = {0};

#ifdef _WIN32
static const char mciAlias[] = "dsplayer_alias";
static int mciOpenOk = 0;
#endif
void initPlaylistFile() {
    if (logged_in_user[0] != '\0')
        snprintf(playlist_file, sizeof(playlist_file), "%s_playlist.txt", logged_in_user);
    else
        snprintf(playlist_file, sizeof(playlist_file), "guest_playlist.txt");
}

void clearPlaylist() {
    struct PlaylistNode *t;
    while (front) {
        t = front;
        front = front->next;
        free(t);
    }
    rear = currentSong = NULL;
}

void loadPlaylist() {
    clearPlaylist();
    FILE *fp = fopen(playlist_file, "r");
    if (!fp) return;
    char line[600];
    while (fgets(line, sizeof(line), fp)) {
        line[strcspn(line, "\n")] = '\0';
        struct PlaylistNode *n = malloc(sizeof(struct PlaylistNode));
        strncpy(n->song, line, sizeof(n->song)-1);
        n->song[sizeof(n->song)-1] = '\0';
        n->next = NULL;
        n->prev = rear;
        if (!front) front = rear = n;
        else { rear->next = n; rear = n; }
    }
    fclose(fp);
}

void savePlaylist() {
    FILE *fp = fopen(playlist_file, "w");
    if (!fp) return;
    struct PlaylistNode *t = front;
    while (t) {
        fprintf(fp, "%s\n", t->song);
        t = t->next;
    }
    fclose(fp);
}

void enqueuePlaylist(const char *song) {
    struct PlaylistNode *n = malloc(sizeof(struct PlaylistNode));
    strncpy(n->song, song, sizeof(n->song)-1);
    n->song[sizeof(n->song)-1] = '\0';
    n->next = NULL;
    n->prev = rear;
    if (!front) front = rear = n;
    else { rear->next = n; rear = n; }
    savePlaylist();
    printf("Added '%s' to playlist.\n", song);
}

void dequeuePlaylist() {
    if (!front) { printf("Playlist empty.\n"); return; }
    struct PlaylistNode *t = front;
    printf("Removed '%s'.\n", t->song);
    front = front->next;
    if (front) front->prev = NULL;
    free(t);
    if (!front) rear = NULL;
    savePlaylist();
}

void displayPlaylist() {
    if (!front) { printf("Playlist empty.\n"); return; }
    int i = 1;
    struct PlaylistNode *t = front;
    while (t) {
        printf("%d. %s\n", i++, t->song);
        t = t->next;
    }
}

static void buildPaths(const char *song, char *fullFilePathForMCI, size_t mciSz, char *fileUrlForBrowser, size_t urlSz) {
    char cwd[PATH_MAX + 20];
    if (GetCwd(cwd, sizeof(cwd)) == NULL) {
        strncpy(fullFilePathForMCI, song, mciSz-1);
        fullFilePathForMCI[mciSz-1] = '\0';
        snprintf(fileUrlForBrowser, urlSz, "file:///%s", song);
        return;
    }

    char fullpath[PATH_MAX + 600];
    #ifdef _WIN32
        snprintf(fullpath, sizeof(fullpath), "%s\\%s", cwd, song);
    #else
        snprintf(fullpath, sizeof(fullpath), "%s/%s", cwd, song);
    #endif
    strncpy(fullFilePathForMCI, fullpath, mciSz-1);
    fullFilePathForMCI[mciSz-1] = '\0';

    char tmp[PATH_MAX + 600];
    #ifdef _WIN32
        int ti = 0;
        for (int i = 0; fullpath[i] && ti < (int)sizeof(tmp)-1; ++i) {
            char c = fullpath[i];
            if (c == '\\') tmp[ti++] = '/';
            else tmp[ti++] = c;
        }
        tmp[ti] = '\0';
        char prefixed[PATH_MAX + 800];
        snprintf(prefixed, sizeof(prefixed), "file:///%s", tmp);
        int j = 0;
        for (int i = 0; prefixed[i] && j < (int)urlSz-1; ++i) {
            if (prefixed[i] == ' ') {
                if (j + 3 < (int)urlSz) { fileUrlForBrowser[j++] = '%'; fileUrlForBrowser[j++] = '2'; fileUrlForBrowser[j++] = '0'; }
            } else fileUrlForBrowser[j++] = prefixed[i];
        }
        fileUrlForBrowser[j] = '\0';
    #else
        snprintf(fileUrlForBrowser, urlSz, "file://%s", fullpath);
    #endif
}

#ifdef _WIN32
static void mciCloseAlias() {
    char cmd[512];
    snprintf(cmd, sizeof(cmd), "stop %s", mciAlias);
    mciSendStringA(cmd, NULL, 0, NULL);
    snprintf(cmd, sizeof(cmd), "close %s", mciAlias);
    mciSendStringA(cmd, NULL, 0, NULL);
}

static int mciOpenFile(const char *path) {
    char cmd[1200];
    snprintf(cmd, sizeof(cmd), "open \"%s\" type mpegvideo alias %s", path, mciAlias);
    if (mciSendStringA(cmd, NULL, 0, NULL) != 0) return 0;
    return 1;
}

static void mciPlay() {
    char cmd[256];
    snprintf(cmd, sizeof(cmd), "play %s", mciAlias);
    mciSendStringA(cmd, NULL, 0, NULL);
}

static void mciPause() {
    char cmd[256];
    snprintf(cmd, sizeof(cmd), "pause %s", mciAlias);
    mciSendStringA(cmd, NULL, 0, NULL);
}

static void mciResume() {
    char cmd[256];
    snprintf(cmd, sizeof(cmd), "resume %s", mciAlias);
    mciSendStringA(cmd, NULL, 0, NULL);
}
#endif

void openFileWithDefaultApp(const char *fileAndParams) {
    char cwd[PATH_MAX + 20];
    if (GetCwd(cwd, sizeof(cwd)) == NULL) {
#ifdef _WIN32
        char cmd[1200];
        snprintf(cmd, sizeof(cmd), "start \"\" \"%s\"", fileAndParams);
        system(cmd);
#else
        char cmd[1200];
        snprintf(cmd, sizeof(cmd), "xdg-open \"%s\"", fileAndParams);
        system(cmd);
#endif
        return;
    }

    for (int i = 0; cwd[i]; ++i) if (cwd[i] == '\\') cwd[i] = '/';

    char full[2000];
    snprintf(full, sizeof(full), "file:///%s/%s", cwd, fileAndParams);

    char encoded[2500];
    int j = 0;
    for (int i = 0; full[i] && j < (int)sizeof(encoded)-1; ++i) {
        if (full[i] == ' ') { encoded[j++] = '%'; encoded[j++] = '2'; encoded[j++] = '0'; }
        else encoded[j++] = full[i];
    }
    encoded[j] = '\0';

#ifdef _WIN32
    char cmd[3000];
    snprintf(cmd, sizeof(cmd), "start \"\" \"%s\"", encoded);
    system(cmd);
#else
    char cmd[3000];
    snprintf(cmd, sizeof(cmd), "xdg-open \"%s\"", encoded);
    system(cmd);
#endif
}

static void urlencode_simple(const char* in, char* out, size_t outsz) {
    size_t i=0, j=0;
    while (in[i] && j + 4 < outsz) {
        if (in[i] == ' ') { out[j++] = '%'; out[j++] = '2'; out[j++] = '0'; }
        else out[j++] = in[i];
        i++;
    }
    out[j] = '\0';
}

void openFrontendWithPlaylist() {
    if (!front) { openFileWithDefaultApp("index.html"); return; }
    char query[8192];
    char enc[700];
    strcpy(query, "index.html?playlist=");
    struct PlaylistNode *t = front;
    int first = 1;
    while (t) {
        char fileUrl[1200];
        char mciPath[1200];
        buildPaths(t->song, mciPath, sizeof(mciPath), fileUrl, sizeof(fileUrl));
        if (!first) strcat(query, "|");
        strcat(query, fileUrl); 
        first = 0;
        t = t->next;
    }
    openFileWithDefaultApp(query);
}

static int paused_via_mci = 0;
static int fallback_mode = 0;

void playSong() {
    if (!front) { printf("Playlist empty.\n"); return; }
    if (!currentSong) currentSong = front;
    char mciPath[1200], fileUrl[1200];
    buildPaths(currentSong->song, mciPath, sizeof(mciPath), fileUrl, sizeof(fileUrl));

#ifdef _WIN32
    mciCloseAlias();
    if (mciOpenFile(mciPath)) {
        mciOpenOk = 1;
        fallback_mode = 0;
        mciPlay();
        paused_via_mci = 0;
        printf("Now Playing (console - MCI): %s\n", currentSong->song);
        return;
    }
    mciOpenOk = 0;
#endif

    fallback_mode = 1;
    printf("Now Playing (console - system): %s\n", currentSong->song);
#ifdef _WIN32
    char cmd[1600];
    snprintf(cmd, sizeof(cmd), "start \"\" \"%s\"", mciPath);
    system(cmd);
#else
    char cmd[1600];
    snprintf(cmd, sizeof(cmd), "xdg-open \"%s\"", mciPath);
    system(cmd);
#endif
}

void pausePlayback() {
#ifdef _WIN32
    if (mciOpenOk) {
        mciPause();
        paused_via_mci = 1;
        printf("Paused (console).\n");
        return;
    }
#endif
    if (fallback_mode) {
        printf("Pause not supported in fallback system player.\n");
        return;
    }
    printf("Nothing to pause.\n");
}

void resumePlayback() {
#ifdef _WIN32
    if (mciOpenOk && paused_via_mci) {
        mciResume();
        paused_via_mci = 0;
        printf("Resumed (console).\n");
        return;
    }
#endif
    if (fallback_mode) {
        printf("Resume not supported in fallback system player.\n");
        return;
    }
    printf("Nothing to resume.\n");
}

void playNextSong() {
    if (!front) { printf("Playlist empty.\n"); return; }
    if (!currentSong) currentSong = front;
    else if (currentSong->next) currentSong = currentSong->next;
    playSong();
}

void playPreviousSong() {
    if (!front) { printf("Playlist empty.\n"); return; }
    if (!currentSong) currentSong = front;
    else if (currentSong->prev) currentSong = currentSong->prev;
    playSong();
}
