#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "login_parth.c"
#include "song_lib_bst_ujjwal.c"
#include "playlist_queue_angel.c"
#include "undo_stack_ui_vaibhav.c"

int main() {
    int choice;
    show_auth_menu();

    initPlaylistFile();
    loadPlaylist();

    while (1) {
        printf("\n====++== DS MUSIC PLAYER ==++====\n");
        if (logged_in_user[0] != '\0')
            printf("Logged in as: %s\n", logged_in_user);
        else
            printf("Logged in as: Guest\n");
        printf("1. Add Song to Library\n");
        printf("2. View Library\n");
        printf("3. Search Song\n");
        printf("4. Add Song to Playlist\n");
        printf("5. View Playlist\n");
        printf("6. Remove Song from Playlist\n");
        printf("7. Undo Last Action\n");
        printf("8. Logout\n");
        printf("9. Play Song \n");
        printf("10. Next Song\n");
        printf("11. Previous Song\n");
        printf("12. Open Frontend in Browser\n");
        printf("13. Exit\n");

        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            choice = 0;
        }
        if (choice == 1) addSongToLibrary();
        else if (choice == 2) displayLibrary();
        else if (choice == 3) searchSong();
        else if (choice == 4) {
            char song[300];
            printf("Enter song name : ");
            getchar();
            if (!fgets(song, sizeof(song), stdin)) continue;
            song[strcspn(song, "\n")] = '\0';
            enqueuePlaylist(song);
            push(song);
        }
        else if (choice == 5) displayPlaylist();
        else if (choice == 6) dequeuePlaylist();
        else if (choice == 7) undoLast();
        else if (choice == 8) {
            logout_user();
            clearPlaylist();
            show_auth_menu();
            initPlaylistFile();
            loadPlaylist();
        }
        else if (choice == 9) playSong();
        else if (choice == 10) playNextSong();
        else if (choice == 11) playPreviousSong();
        else if (choice == 12) openFrontendWithPlaylist();
        else if (choice == 13) {
            break;
        }
        else printf("Invalid choice.\n");
    }
    return 0;
}
