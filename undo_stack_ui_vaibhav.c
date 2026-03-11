/* undo_stack_ui_vaibhav.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct StackNode {
    char song[300];
    struct StackNode *next;
};
static struct StackNode *top = NULL;
void push(const char *song) {
    struct StackNode *n = malloc(sizeof(struct StackNode));
    strncpy(n->song, song, sizeof(n->song)-1);
    n->song[sizeof(n->song)-1] = '\0';
    n->next = top;
    top = n;
}
char *pop() {
    if (!top) return NULL;
    struct StackNode *t = top;
    top = top->next;
    char *res = malloc(300);
    strcpy(res, t->song);
    free(t);
    return res;
}
extern void dequeuePlaylist();
void undoLast() {
    char *s = pop();
    if (!s) { printf("Nothing to undo.\n"); return; }
    dequeuePlaylist();
    printf("Undone: %s\n", s);
    free(s);
}
