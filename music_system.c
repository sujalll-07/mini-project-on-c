#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 20
#define MAX 20

typedef struct {
    char title[30];
    char artist[30];
} Song;

typedef struct Node {
    int id;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct TreeNode {
    int id;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

typedef struct {
    int arr[SIZE];
    int top;
} Stack;

typedef struct {
    int a[SIZE];
    int f;
    int r;
} Queue;

Song library[MAX];
int songCount = 0;
int adj[MAX][MAX];
Node *head = NULL;
Node *current = NULL;
TreeNode *root = NULL;
int nowPlaying = -1;

int isValidSong(int id) {
    return id >= 1 && id <= songCount;
}

void printSong(int id) {
    printf("[%d] %s - %s\n", id, library[id - 1].title, library[id - 1].artist);
}

void push(Stack *p, int ele) {
    if (p->top == SIZE - 1) {
        printf("Stack Overflow\n");
    } else {
        p->top++;
        p->arr[p->top] = ele;
    }
}

int pop(Stack *p) {
    if (p->top == -1) {
        printf("Stack Underflow\n");
        return -1;
    } else {
        return p->arr[p->top--];
    }
}

int peek(Stack *p) {
    if (p->top == -1) {
        printf("Stack is empty\n");
        return -1;
    } else {
        return p->arr[p->top];
    }
}

int isStackEmpty(Stack *p) {
    return p->top == -1;
}

void displayStack(Stack *p) {
    int i;
    if (p->top == -1) {
        printf("History is empty\n");
    } else {
        for (i = p->top; i >= 0; i--) {
            printSong(p->arr[i]);
        }
    }
}

void pushHistory(Stack *p, int ele) {
    int i;
    if (p->top == SIZE - 1) {
        for (i = 0; i < SIZE - 1; i++) {
            p->arr[i] = p->arr[i + 1];
        }
        p->top--;
    }
    push(p, ele);
}

int enqueue(Queue *p, int ele) {
    if ((p->r + 1) % SIZE == p->f) {
        printf("Queue Overflow\n");
        return 0;
    } else if (p->f == -1 && p->r == -1) {
        p->f = p->r = 0;
        p->a[p->r] = ele;
    } else {
        p->r = (p->r + 1) % SIZE;
        p->a[p->r] = ele;
    }
    return 1;
}

int dequeue(Queue *p) {
    int x;
    if (p->f == -1 && p->r == -1) {
        printf("Queue Underflow\n");
        return -1;
    } else if (p->f == p->r) {
        x = p->a[p->f];
        p->f = p->r = -1;
        return x;
    } else {
        x = p->a[p->f];
        p->f = (p->f + 1) % SIZE;
        return x;
    }
}

int isQueueEmpty(Queue *p) {
    return p->f == -1 && p->r == -1;
}

void displayQueue(Queue *p) {
    int i;
    if (isQueueEmpty(p)) {
        printf("Play Next queue is empty\n");
    } else {
        i = p->f;
        while (i != p->r) {
            printSong(p->a[i]);
            i = (i + 1) % SIZE;
        }
        printSong(p->a[p->r]);
    }
}

TreeNode *createTreeNode(int id) {
    TreeNode *n = (TreeNode *)malloc(sizeof(TreeNode));
    n->id = id;
    n->left = NULL;
    n->right = NULL;
    return n;
}

TreeNode *insertTree(TreeNode *r, int id) {
    if (r == NULL) {
        return createTreeNode(id);
    }
    if (strcmp(library[id - 1].title, library[r->id - 1].title) < 0) {
        r->left = insertTree(r->left, id);
    } else {
        r->right = insertTree(r->right, id);
    }
    return r;
}

int searchTree(TreeNode *r, char title[]) {
    int result;
    if (r == NULL) {
        return -1;
    }
    result = strcmp(title, library[r->id - 1].title);
    if (result == 0) {
        return r->id;
    } else if (result < 0) {
        return searchTree(r->left, title);
    } else {
        return searchTree(r->right, title);
    }
}

void inorder(TreeNode *r) {
    if (r != NULL) {
        inorder(r->left);
        printSong(r->id);
        inorder(r->right);
    }
}

int addRelation(int a, int b) {
    if (!isValidSong(a) || !isValidSong(b)) {
        printf("Invalid song id\n");
        return 0;
    } else if (a == b) {
        printf("A song cannot be related to itself\n");
        return 0;
    } else {
        adj[a - 1][b - 1] = 1;
        adj[b - 1][a - 1] = 1;
        return 1;
    }
}

void bfs(int start) {
    Queue q;
    int visited[MAX];
    int dist[MAX];
    int i, v, found;
    q.f = -1;
    q.r = -1;
    found = 0;
    for (i = 0; i < songCount; i++) {
        visited[i] = 0;
        dist[i] = 0;
    }
    visited[start - 1] = 1;
    enqueue(&q, start);
    while (!isQueueEmpty(&q)) {
        v = dequeue(&q);
        for (i = 0; i < songCount; i++) {
            if (adj[v - 1][i] == 1 && visited[i] == 0) {
                visited[i] = 1;
                dist[i] = dist[v - 1] + 1;
                enqueue(&q, i + 1);
                printf("Distance %d: ", dist[i]);
                printSong(i + 1);
                found++;
            }
        }
    }
    if (found == 0) {
        printf("No related songs found\n");
    }
}

int addSongData(char title[], char artist[]) {
    int i;
    if (songCount == MAX) {
        printf("Library Full\n");
        return -1;
    } else if (searchTree(root, title) != -1) {
        printf("Song already exists\n");
        return -1;
    } else {
        strcpy(library[songCount].title, title);
        strcpy(library[songCount].artist, artist);
        songCount++;
        root = insertTree(root, songCount);
        for (i = 0; i < songCount - 1; i++) {
            if (strcmp(library[i].artist, artist) == 0) {
                addRelation(i + 1, songCount);
            }
        }
        return songCount;
    }
}

void addSong() {
    char title[30];
    char artist[30];
    int id;
    printf("Enter title: ");
    scanf(" %29[^\n]", title);
    printf("Enter artist: ");
    scanf(" %29[^\n]", artist);
    id = addSongData(title, artist);
    if (id != -1) {
        printf("Song added with id %d\n", id);
    }
}

void displayLibrary() {
    int i;
    if (songCount == 0) {
        printf("Library is empty\n");
    } else {
        for (i = 1; i <= songCount; i++) {
            printSong(i);
        }
    }
}

void loadSampleSongs() {
    addSongData("I Want It That Way", "Backstreet Boys");
    addSongData("Starboy", "The Weeknd");
    addSongData("Shape of You", "Ed Sheeran");
    addSongData("Perfect", "Ed Sheeran");
    addSongData("Believer", "Imagine Dragons");
    addSongData("Thunder", "Imagine Dragons");
    addSongData("Kesariya", "Arijit Singh");
    addSongData("Tum Hi Ho", "Arijit Singh");
    addSongData("Dancing Queen", "ABBA");
    addRelation(2, 5);
    addRelation(4, 7);
    addRelation(1, 3);
}

Node *createNode(int id) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->id = id;
    n->prev = NULL;
    n->next = NULL;
    return n;
}

Node *findNode(int id) {
    Node *temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

int countNodes() {
    Node *temp = head;
    int count = 0;
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}

void insertAtPosition(int id, int pos) {
    Node *n;
    Node *temp;
    int i, count;
    if (!isValidSong(id)) {
        printf("Invalid song id\n");
        return;
    }
    if (findNode(id) != NULL) {
        printf("Song is already in the playlist\n");
        return;
    }
    count = countNodes();
    if (pos < 1 || pos > count + 1) {
        printf("Invalid position\n");
        return;
    }
    n = createNode(id);
    if (pos == 1) {
        n->next = head;
        if (head != NULL) {
            head->prev = n;
        }
        head = n;
    } else {
        temp = head;
        for (i = 1; i < pos - 1; i++) {
            temp = temp->next;
        }
        n->next = temp->next;
        n->prev = temp;
        if (temp->next != NULL) {
            temp->next->prev = n;
        }
        temp->next = n;
    }
    printf("Added to playlist at position %d\n", pos);
}

void addToPlaylist(int id) {
    insertAtPosition(id, countNodes() + 1);
}

void deleteFromPlaylist(int id) {
    Node *n = findNode(id);
    if (n == NULL) {
        printf("Song is not in the playlist\n");
        return;
    }
    if (n->prev != NULL) {
        n->prev->next = n->next;
    } else {
        head = n->next;
    }
    if (n->next != NULL) {
        n->next->prev = n->prev;
    }
    if (current == n) {
        current = n->prev;
    }
    free(n);
    printf("Removed from playlist\n");
}

void displayPlaylist() {
    Node *temp = head;
    int pos = 1;
    if (head == NULL) {
        printf("Playlist is empty\n");
    } else {
        while (temp != NULL) {
            if (temp->id == nowPlaying) {
                printf("> ");
            } else {
                printf("  ");
            }
            printf("%d. ", pos);
            printSong(temp->id);
            temp = temp->next;
            pos++;
        }
    }
}

void displayPlaylistReverse() {
    Node *temp = head;
    int pos = countNodes();
    if (head == NULL) {
        printf("Playlist is empty\n");
    } else {
        while (temp->next != NULL) {
            temp = temp->next;
        }
        while (temp != NULL) {
            if (temp->id == nowPlaying) {
                printf("> ");
            } else {
                printf("  ");
            }
            printf("%d. ", pos);
            printSong(temp->id);
            temp = temp->prev;
            pos--;
        }
    }
}

void playSong(Stack *h, int id) {
    if (nowPlaying != -1) {
        pushHistory(h, nowPlaying);
    }
    nowPlaying = id;
    printf("Now playing: ");
    printSong(id);
}

void playSongNow(Stack *h, int id) {
    Node *n;
    if (!isValidSong(id)) {
        printf("Invalid song id\n");
    } else {
        playSong(h, id);
        n = findNode(id);
        if (n != NULL) {
            current = n;
        }
    }
}

void startPlaylist(Stack *h) {
    if (head == NULL) {
        printf("Playlist is empty\n");
    } else {
        current = head;
        playSong(h, current->id);
    }
}

void playNext(Stack *h, Queue *q) {
    int id;
    if (!isQueueEmpty(q)) {
        id = dequeue(q);
        playSong(h, id);
    } else if (head == NULL) {
        printf("Nothing to play. Playlist and queue are empty\n");
    } else if (current == NULL) {
        current = head;
        playSong(h, current->id);
    } else {
        if (current->next == NULL) {
            current = head;
        } else {
            current = current->next;
        }
        playSong(h, current->id);
    }
}

void playPrevious(Stack *h) {
    int id;
    Node *n;
    if (isStackEmpty(h)) {
        printf("No previous song\n");
    } else {
        id = pop(h);
        nowPlaying = id;
        n = findNode(id);
        if (n != NULL) {
            current = n;
        }
        printf("Now playing: ");
        printSong(id);
    }
}

void showNowPlaying() {
    if (nowPlaying == -1) {
        printf("Nothing is playing\n");
    } else {
        printf("Now playing: ");
        printSong(nowPlaying);
    }
}

void addToQueue(Queue *q, int id) {
    if (!isValidSong(id)) {
        printf("Invalid song id\n");
    } else if (enqueue(q, id)) {
        printf("Added to Play Next queue\n");
    }
}

void libraryMenu() {
    int choice, id;
    char title[30];
    while (1) {
        printf("\n--- Library ---");
        printf("\n1. Add song");
        printf("\n2. View all songs (by id)");
        printf("\n3. View songs A-Z (BST inorder)");
        printf("\n4. Search song by title (BST)");
        printf("\n5. Back");
        printf("\nEnter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                addSong();
                break;
            case 2:
                displayLibrary();
                break;
            case 3:
                if (root == NULL) {
                    printf("Library is empty\n");
                } else {
                    inorder(root);
                }
                break;
            case 4:
                printf("Enter title: ");
                scanf(" %29[^\n]", title);
                id = searchTree(root, title);
                if (id == -1) {
                    printf("Song not found\n");
                } else {
                    printf("Found: ");
                    printSong(id);
                }
                break;
            case 5:
                return;
            default:
                printf("Invalid choice\n");
        }
    }
}

void playlistMenu() {
    int choice, id, pos;
    while (1) {
        printf("\n--- Playlist ---");
        printf("\n1. Add song to end");
        printf("\n2. Insert song at position");
        printf("\n3. Remove song");
        printf("\n4. Display playlist");
        printf("\n5. Display playlist in reverse");
        printf("\n6. Back");
        printf("\nEnter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                displayLibrary();
                printf("Enter song id: ");
                scanf("%d", &id);
                addToPlaylist(id);
                break;
            case 2:
                displayLibrary();
                printf("Enter song id: ");
                scanf("%d", &id);
                printf("Enter position: ");
                scanf("%d", &pos);
                insertAtPosition(id, pos);
                break;
            case 3:
                displayPlaylist();
                printf("Enter song id to remove: ");
                scanf("%d", &id);
                deleteFromPlaylist(id);
                break;
            case 4:
                displayPlaylist();
                break;
            case 5:
                displayPlaylistReverse();
                break;
            case 6:
                return;
            default:
                printf("Invalid choice\n");
        }
    }
}

void playerMenu(Stack *h, Queue *q) {
    int choice, id;
    while (1) {
        printf("\n--- Player ---");
        printf("\n1. Start playlist from the beginning");
        printf("\n2. Next");
        printf("\n3. Previous");
        printf("\n4. Play a song now (by id)");
        printf("\n5. Now playing");
        printf("\n6. Back");
        printf("\nEnter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                startPlaylist(h);
                break;
            case 2:
                playNext(h, q);
                break;
            case 3:
                playPrevious(h);
                break;
            case 4:
                displayLibrary();
                printf("Enter song id: ");
                scanf("%d", &id);
                playSongNow(h, id);
                break;
            case 5:
                showNowPlaying();
                break;
            case 6:
                return;
            default:
                printf("Invalid choice\n");
        }
    }
}

void queueMenu(Queue *q) {
    int choice, id, x;
    while (1) {
        printf("\n--- Play Next Queue ---");
        printf("\n1. Add song to queue");
        printf("\n2. View queue");
        printf("\n3. Remove first song from queue");
        printf("\n4. Back");
        printf("\nEnter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                displayLibrary();
                printf("Enter song id: ");
                scanf("%d", &id);
                addToQueue(q, id);
                break;
            case 2:
                displayQueue(q);
                break;
            case 3:
                x = dequeue(q);
                if (x != -1) {
                    printf("Removed from queue: ");
                    printSong(x);
                }
                break;
            case 4:
                return;
            default:
                printf("Invalid choice\n");
        }
    }
}

void historyMenu(Stack *h) {
    int choice, x;
    while (1) {
        printf("\n--- History ---");
        printf("\n1. View history (latest first)");
        printf("\n2. Previous song (top of history)");
        printf("\n3. Back");
        printf("\nEnter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                displayStack(h);
                break;
            case 2:
                x = peek(h);
                if (x != -1) {
                    printf("Previous song: ");
                    printSong(x);
                }
                break;
            case 3:
                return;
            default:
                printf("Invalid choice\n");
        }
    }
}

void relatedMenu() {
    int choice, a, b;
    while (1) {
        printf("\n--- Related Songs ---");
        printf("\n1. Link two related songs");
        printf("\n2. Show related songs (BFS)");
        printf("\n3. Back");
        printf("\nEnter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                displayLibrary();
                printf("Enter first song id: ");
                scanf("%d", &a);
                printf("Enter second song id: ");
                scanf("%d", &b);
                if (addRelation(a, b)) {
                    printf("Songs linked\n");
                }
                break;
            case 2:
                displayLibrary();
                printf("Enter song id: ");
                scanf("%d", &a);
                if (isValidSong(a)) {
                    bfs(a);
                } else {
                    printf("Invalid song id\n");
                }
                break;
            case 3:
                return;
            default:
                printf("Invalid choice\n");
        }
    }
}

int main() {
    Stack history;
    Queue playNextQueue;
    int choice;

    history.top = -1;
    playNextQueue.f = -1;
    playNextQueue.r = -1;

    loadSampleSongs();

    while (1) {
        printf("\n===== Music Playlist System =====");
        printf("\n1. Library");
        printf("\n2. Playlist");
        printf("\n3. Player");
        printf("\n4. Play Next Queue");
        printf("\n5. History");
        printf("\n6. Related Songs");
        printf("\n7. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                libraryMenu();
                break;
            case 2:
                playlistMenu();
                break;
            case 3:
                playerMenu(&history, &playNextQueue);
                break;
            case 4:
                queueMenu(&playNextQueue);
                break;
            case 5:
                historyMenu(&history);
                break;
            case 6:
                relatedMenu();
                break;
            case 7:
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }
}