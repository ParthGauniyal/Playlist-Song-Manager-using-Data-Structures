#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Song {
    char name[300];
    struct Song *left, *right;
};
struct Song *libraryRoot = NULL;

struct Song *createNode(const char *name) {
    struct Song *s = malloc(sizeof(struct Song));
    strncpy(s->name, name, sizeof(s->name)-1);
    s->name[sizeof(s->name)-1] = '\0';
    s->left = s->right = NULL;
    return s;
}

struct Song *insertSong(struct Song *root, const char *name) {
    if (!root) return createNode(name);
    int cmp = strcmp(name, root->name);
    if (cmp < 0) root->left = insertSong(root->left, name);
    else if (cmp > 0) root->right = insertSong(root->right, name);
    return root;
}

void addSongToLibrary() {
    char name[300];
    printf("Enter song name : ");
    getchar();
    if (!fgets(name, sizeof(name), stdin)) return;
    name[strcspn(name, "\n")] = '\0';
    libraryRoot = insertSong(libraryRoot, name);
    printf("Added '%s' to library.\n", name);
}

void displayInOrder(struct Song *r) {
    if (!r) return;
    displayInOrder(r->left);
    printf("%s\n", r->name);
    displayInOrder(r->right);
}

void displayLibrary() {
    if (!libraryRoot) { printf("Library empty.\n"); return; }
    displayInOrder(libraryRoot);
}

void searchSong() {
    char name[300];
    printf("Search song : ");
    getchar();
    if (!fgets(name, sizeof(name), stdin)) return;
    name[strcspn(name, "\n")] = '\0';
    struct Song *t = libraryRoot;
    while (t) {
        int cmp = strcmp(name, t->name);
        if (cmp == 0) { printf("Found: %s\n", t->name); return; }
        t = (cmp < 0) ? t->left : t->right;
    }
    printf("Not found.\n");
}
