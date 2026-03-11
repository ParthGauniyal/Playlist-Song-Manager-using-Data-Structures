#include <stdio.h>
#include <stdlib.h>
#include <string.h>
char logged_in_user[50] = "";

int signup_user() {
    char u[50], p[50];
    printf("New username: ");
    scanf("%s", u);
    printf("New password: ");
    scanf("%s", p);

    FILE *fp = fopen("users.txt", "a+");
    if (!fp) return 0;
    char fu[50], fpw[50];
    rewind(fp);
    while (fscanf(fp, "%s %s", fu, fpw) == 2) {
        if (strcmp(fu, u) == 0) { printf("User exists.\n"); fclose(fp); return 0; }
    }
    fprintf(fp, "%s %s\n", u, p);
    fclose(fp);
    printf("SUccessfully Signed up.\n");
    return 1;
}
int login_user() {
    char u[50], p[50];
    printf("Username: ");
    scanf("%s", u);
    printf("Password: ");
    scanf("%s", p);
    FILE *fp = fopen("users.txt", "r");
    if (!fp) { printf("No users. Signup first.\n"); return 0; }
    char fu[50], fpw[50];
    while (fscanf(fp, "%s %s", fu, fpw) == 2) {
        if (strcmp(fu, u) == 0 && strcmp(fpw, p) == 0) {
            strcpy(logged_in_user, u);
            fclose(fp);
            printf("login successful welcome %s\n", logged_in_user);
            return 1;
        }
    }
    fclose(fp);
    printf("Login failed.\n");
    return 0;
}
void logout_user() {
    if (logged_in_user[0]) {
        printf("Logged out: %s\n", logged_in_user);
        logged_in_user[0] = '\0';
    } else printf("No user logged in.\n");
}
void show_auth_menu() {
    int c;
    while (1) {
        printf("\n=== AUTH MENU ===\n1. Signup\n2. Login\n3. Continue as Guest\n4. Exit\nEnter your choice: ");
        if (scanf("%d", &c) != 1) { 
            int ch;
             while ((ch=getchar())!='\n' && ch!=EOF) {} c = 0; }
        if (c == 1) signup_user();
        else if (c == 2 && login_user()) break;
        else if (c == 3) break;
        else if (c == 4) exit(0);
        else printf("Invalid.\n");
    }
}
