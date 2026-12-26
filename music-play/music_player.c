#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 100
#define MAX_ARTIST_LEN 100
#define MAX_ALBUM_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char artist[MAX_ARTIST_LEN];
    char album[MAX_ALBUM_LEN];
} Song;

typedef struct ListNode {
    Song song;
    struct ListNode *next;
} ListNode;

typedef struct QueueNode {
    Song song;
    struct QueueNode *next;
} QueueNode;

typedef struct Queue {
    QueueNode *front, *rear;
    int size;
} Queue;

typedef struct StackNode {
    Song song;
    struct StackNode *next;
} StackNode;

typedef struct Stack {
    StackNode *top;
    int size;
} Stack;

// 歌曲列表、播放队列和历史记录使用相同的显示格式。
void printSong(int index, Song song) {
    printf("%4d | %s | %s | %s\n", index, song.name, song.artist, song.album);
}

void printTableHeader(void) {
    puts("序号 | 歌曲名称 | 歌手 | 专辑");
    puts("----------------------------------------");
}

// 单链表：按添加顺序保存歌曲，按名称操作第一个匹配项。
ListNode *createListNode(Song song) {
    ListNode *node = malloc(sizeof *node);
    if (node == NULL) {
        puts("内存分配失败，无法添加歌曲。");
        return NULL;
    }
    node->song = song;
    node->next = NULL;
    return node;
}

void addSongToList(ListNode **head, Song song) {
    if (head == NULL || song.name[0] == '\0') return;
    ListNode *node = createListNode(song);
    if (node == NULL) return;

    if (*head == NULL) {
        *head = node;
    } else {
        ListNode *tail = *head;
        while (tail->next != NULL) tail = tail->next;
        tail->next = node;
    }
    printf("已添加《%s》。\n", song.name);
}

ListNode *findSongInList(ListNode *head, const char *name) {
    if (name == NULL) return NULL;
    ListNode *p;
    for (p = head; p != NULL; p = p->next) {
        if (strcmp(p->song.name, name) == 0) return p;
    }
    return NULL;
}

int deleteSongFromList(ListNode **head, const char *name) {
    if (head == NULL || name == NULL) return 0;
    ListNode *prev = NULL, *p = *head;
    while (p != NULL && strcmp(p->song.name, name) != 0) {
        prev = p;
        p = p->next;
    }
    if (p == NULL) return 0;

    if (prev == NULL) *head = p->next;
    else prev->next = p->next;
    free(p);
    return 1;
}

void displayAllSongs(const ListNode *head) {
    if (head == NULL) {
        puts("歌曲列表为空。");
        return;
    }
    puts("\n歌曲列表");
    printTableHeader();
    int index = 1;
    const ListNode *p;
    for (p = head; p != NULL; p = p->next)
        printSong(index++, p->song);
}

void sortSongsByName(ListNode **head) {
    if (head == NULL || *head == NULL) return;
    // 每轮冒泡后，end 及其后面的歌曲已经有序。
    ListNode *end = NULL;
    int swapped;
    do {
        ListNode *p = *head;
        swapped = 0;
        while (p->next != end) {
            if (strcmp(p->song.name, p->next->song.name) > 0) {
                Song temp = p->song;
                p->song = p->next->song;
                p->next->song = temp;
                swapped = 1;
            }
            p = p->next;
        }
        end = p;
    } while (swapped);
}

int getListLength(const ListNode *head) {
    int length = 0;
    const ListNode *p;
    for (p = head; p != NULL; p = p->next) length++;
    return length;
}

const Song *getRandomSong(const ListNode *head) {
    int length = getListLength(head);
    if (length == 0) return NULL;
    int index = rand() % length;
    int i;
    for (i = 0; i < index; i++) head = head->next;
    return &head->song;
}

void clearList(ListNode **head) {
    if (head == NULL) return;
    while (*head != NULL) {
        ListNode *old = *head;
        *head = old->next;
        free(old);
    }
}

// 链队列：队尾入队，队头出队。每个节点保存独立的歌曲副本。
void initQueue(Queue *queue) {
    if (queue == NULL) return;
    queue->front = queue->rear = NULL;
    queue->size = 0;
}

void enqueue(Queue *queue, Song song) {
    if (queue == NULL) return;
    QueueNode *node = malloc(sizeof *node);
    if (node == NULL) {
        puts("内存分配失败，无法加入队列。");
        return;
    }
    node->song = song;
    node->next = NULL;
    if (queue->rear == NULL) queue->front = node;
    else queue->rear->next = node;
    queue->rear = node;
    queue->size++;
    printf("《%s》已加入播放队列。\n", song.name);
}

int dequeue(Queue *queue, Song *song) {
    if (queue == NULL || song == NULL || queue->front == NULL) return 0;
    QueueNode *old = queue->front;
    *song = old->song;
    queue->front = old->next;
    if (queue->front == NULL) queue->rear = NULL;
    queue->size--;
    free(old);
    return 1;
}

void displayQueue(const Queue *queue) {
    if (queue == NULL || queue->front == NULL) {
        puts("播放队列为空。");
        return;
    }
    printf("\n播放队列（共 %d 首，最先播放的排在前面）\n", queue->size);
    printTableHeader();
    int index = 1;
    const QueueNode *p;
    for (p = queue->front; p != NULL; p = p->next)
        printSong(index++, p->song);
}

void clearQueue(Queue *queue) {
    Song song;
    while (dequeue(queue, &song)) {
        // dequeue 负责释放节点并更新队头、队尾和长度。
    }
}

void shuffleQueue(Queue *queue) {
    if (queue == NULL || queue->size <= 1) {
        puts("队列不足两首，无需打乱。");
        return;
    }
    // 用指针数组进行 Fisher-Yates 洗牌，复用原节点，避免重新入队。
    QueueNode **nodes = malloc((size_t)queue->size * sizeof *nodes);
    if (nodes == NULL) {
        puts("内存分配失败，队列顺序保持不变。");
        return;
    }
    QueueNode *p = queue->front;
    int i;
    for (i = 0; i < queue->size; i++) {
        nodes[i] = p;
        p = p->next;
    }
    for (i = queue->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        QueueNode *temp = nodes[i];
        nodes[i] = nodes[j];
        nodes[j] = temp;
    }
    for (i = 1; i < queue->size; i++) nodes[i - 1]->next = nodes[i];
    queue->front = nodes[0];
    queue->rear = nodes[queue->size - 1];
    queue->rear->next = NULL;
    free(nodes);
    puts("播放队列已随机打乱。");
}

// 链栈：最近播放的歌曲放在栈顶。
void initStack(Stack *stack) {
    if (stack == NULL) return;
    stack->top = NULL;
    stack->size = 0;
}

int push(Stack *stack, Song song) {
    if (stack == NULL) return 0;
    StackNode *node = malloc(sizeof *node);
    if (node == NULL) {
        puts("内存分配失败，无法记录播放历史。");
        return 0;
    }
    node->song = song;
    node->next = stack->top;
    stack->top = node;
    stack->size++;
    return 1;
}

int pop(Stack *stack, Song *song) {
    if (stack == NULL || song == NULL || stack->top == NULL) return 0;
    StackNode *old = stack->top;
    *song = old->song;
    stack->top = old->next;
    stack->size--;
    free(old);
    return 1;
}

void displayStack(const Stack *stack) {
    if (stack == NULL || stack->top == NULL) {
        puts("播放历史为空。");
        return;
    }
    printf("\n播放历史（共 %d 首，最近播放的排在前面）\n", stack->size);
    printTableHeader();
    int index = 1;
    const StackNode *p;
    for (p = stack->top; p != NULL; p = p->next)
        printSong(index++, p->song);
}

void clearStack(Stack *stack) {
    Song song;
    while (pop(stack, &song)) {
        // 逐个弹出并释放栈顶节点。
    }
}

// 每次读完整的一行。超长时丢弃这一行剩余的内容，避免串到下一项。
int readLine(const char *prompt, char *text, int capacity, int allowEmpty) {
    if (prompt == NULL || text == NULL || capacity < 2) return 0;
    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        if (fgets(text, capacity, stdin) == NULL) return 0;
        if (strchr(text, '\n') == NULL) {
            int c = getchar();
            if (c != '\n' && c != EOF) {
                while (c != '\n' && c != EOF) c = getchar();
                printf("输入过长，最多允许 %d 字节，请重新输入。\n", capacity - 1);
                continue;
            }
        }
        text[strcspn(text, "\r\n")] = '\0';
        if (text[strspn(text, " \t")] != '\0') return 1;
        if (allowEmpty) {
            text[0] = '\0';
            return 1;
        }
        puts("内容不能为空，请重新输入。");
    }
}

Song inputSong(void) {
    Song song = {0};
    if (!readLine("歌曲名称：", song.name, sizeof song.name, 0) ||
        !readLine("歌手：", song.artist, sizeof song.artist, 0) ||
        !readLine("专辑：", song.album, sizeof song.album, 0)) {
        song.name[0] = '\0';  // 输入中断时不添加不完整的记录
    }
    return song;
}

int modifySongInList(ListNode *head, const char *name) {
    ListNode *node = findSongInList(head, name);
    if (node == NULL) {
        puts("未找到歌曲。");
        return 0;
    }
    puts("当前信息如下，直接回车可保留对应的原值。");
    printTableHeader();
    printSong(1, node->song);

    Song updated = {0};
    if (!readLine("新名称：", updated.name, sizeof updated.name, 1) ||
        !readLine("新歌手：", updated.artist, sizeof updated.artist, 1) ||
        !readLine("新专辑：", updated.album, sizeof updated.album, 1)) return 0;

    if (updated.name[0]) strcpy(node->song.name, updated.name);
    if (updated.artist[0]) strcpy(node->song.artist, updated.artist);
    if (updated.album[0]) strcpy(node->song.album, updated.album);
    puts("修改成功。");
    return 1;
}

void showMainMenu(void) {
    puts("\n========== 音乐播放器 ==========");
    puts("1. 歌曲管理\n2. 播放队列管理\n3. 播放历史查看");
    puts("4. 播放队列中的下一首\n5. 从歌曲列表随机播放\n0. 退出程序");
}

void showSongMenu(void) {
    puts("\n========== 歌曲管理 ==========");
    puts("1. 添加歌曲\n2. 删除歌曲\n3. 修改歌曲\n4. 查询歌曲");
    puts("5. 显示所有歌曲\n6. 按名称排序\n0. 返回主菜单");
}

void showQueueMenu(void) {
    puts("\n========== 播放队列管理 ==========");
    puts("1. 添加歌曲到播放队列\n2. 显示播放队列");
    puts("3. 清空播放队列\n4. 随机打乱播放队列\n0. 返回主菜单");
}

int readChoice(int maxChoice) {
    char line[32];
    while (readLine("请选择操作：", line, sizeof line, 0)) {
        char *p = line + strspn(line, " \t");
        if (*p >= '0' && *p <= '0' + maxChoice &&
            p[1 + strspn(p + 1, " \t")] == '\0') return *p - '0';
        printf("无效的选择，请输入 0 到 %d 之间的数字。\n", maxChoice);
    }
    return 0;
}

void manageSongs(ListNode **head) {
    char name[MAX_NAME_LEN];
    while (1) {
        showSongMenu();
        int choice = readChoice(6);
        if (choice >= 2 && choice <= 4 &&
            !readLine("请输入歌曲名称：", name, sizeof name, 0)) return;

        switch (choice) {
            case 1: {
                Song song = inputSong();
                if (song.name[0] == '\0') return;
                addSongToList(head, song);
                break;
            }
            case 2:
                puts(deleteSongFromList(head, name) ? "删除成功。" : "未找到歌曲。");
                break;
            case 3:
                modifySongInList(*head, name);
                break;
            case 4: {
                ListNode *found = findSongInList(*head, name);
                if (found == NULL) puts("未找到歌曲。");
                else {
                    printTableHeader();
                    printSong(1, found->song);
                }
                break;
            }
            case 5:
                displayAllSongs(*head);
                break;
            case 6:
                sortSongsByName(head);
                displayAllSongs(*head);
                break;
            case 0:
                return;
        }
    }
}

void manageQueue(Queue *queue, ListNode *head) {
    char name[MAX_NAME_LEN];
    while (1) {
        showQueueMenu();
        switch (readChoice(4)) {
            case 1: {
                if (!readLine("请输入要入队的歌曲名称：", name, sizeof name, 0)) return;
                ListNode *found = findSongInList(head, name);
                if (found != NULL) enqueue(queue, found->song);
                else puts("未找到歌曲，请先在歌曲管理中添加。");
                break;
            }
            case 2:
                displayQueue(queue);
                break;
            case 3:
                clearQueue(queue);
                puts("播放队列已清空。");
                break;
            case 4:
                shuffleQueue(queue);
                break;
            case 0:
                return;
        }
    }
}

// 通过终端输出模拟播放。先确保能记录历史，再移除队头。
int playSong(Stack *history, Song song) {
    if (!push(history, song)) return 0;
    printf("正在播放：《%s》 | 歌手：%s | 专辑：%s\n", song.name, song.artist, song.album);
    puts("播放完成！");
    return 1;
}

int main(void) {
    ListNode *songList = NULL;
    Queue playQueue;
    Stack playHistory;
    initQueue(&playQueue);
    initStack(&playHistory);
    srand((unsigned int)time(NULL));
    puts("欢迎使用音乐播放器！");

    while (1) {
        showMainMenu();
        int choice = readChoice(5);
        if (choice == 0) break;
        switch (choice) {
            case 1:
                manageSongs(&songList);
                break;
            case 2:
                manageQueue(&playQueue, songList);
                break;
            case 3:
                displayStack(&playHistory);
                break;
            case 4:
                if (playQueue.front == NULL) puts("播放队列为空。");
                else if (playSong(&playHistory, playQueue.front->song)) {
                    Song played;
                    dequeue(&playQueue, &played);
                }
                break;
            case 5: {
                const Song *song = getRandomSong(songList);
                if (song == NULL) puts("歌曲列表为空。");
                else playSong(&playHistory, *song);
                break;
            }
        }
    }

    clearList(&songList);
    clearQueue(&playQueue);
    clearStack(&playHistory);
    puts("感谢使用，再见！");
    return 0;
}
