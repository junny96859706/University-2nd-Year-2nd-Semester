#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

// =========================================================
// 공통 입력 유틸리티 ('=' 나올 때까지 숫자 입력)
// =========================================================
int input_numbers(int arr[]) {
    int n = 0;
    char ch;
    printf("숫자 입력 (공백 구분, 끝은 '=' 입력): ");
    while (n < MAX_SIZE && scanf("%d", &arr[n]) == 1) {
        n++;
    }
    if (scanf(" %c", &ch) != 1 || ch != '=') {
        printf("입력 오류! 숫자 입력 후 마지막에 '='를 입력하세요.\n");
        while (getchar() != '\n' && !feof(stdin));
        return -1;
    }
    return n;
}

// =========================================================
// 1. 배열 기반 탐색 (이진 탐색 & 보간 탐색)
// =========================================================
void run_binary_search(int list[], int n, int key) {
    int low = 0, high = n - 1, middle;
    int step = 1, comp = 0;

    printf("\n[이진 탐색 추적: key = %d]\n", key);
    printf("--------------------------------------------------\n");
    while (low <= high) {
        middle = (low + high) / 2;
        comp++;
        printf("Step %d: low=%d, high=%d -> middle=%d (list[%d]=%d)\n",
            step++, low, high, middle, middle, list[middle]);

        if (key == list[middle]) {
            printf("=> [탐색 성공] 인덱스: %d | 총 비교 횟수: %d회\n", middle, comp);
            return;
        }
        else if (key > list[middle]) {
            low = middle + 1;
        }
        else {
            high = middle - 1;
        }
    }
    printf("=> [탐색 실패] 종료 시점 low=%d, high=%d | 총 비교 횟수: %d회\n", low, high, comp);
}

void run_interpol_search(int list[], int n, int key) {
    int low = 0, high = n - 1, j;
    int step = 1, comp = 0;

    printf("\n[보간 탐색 추적: key = %d]\n", key);
    printf("--------------------------------------------------\n");
    while ((list[high] >= key) && (key > list[low])) {
        if (list[high] == list[low]) break;
        j = (int)((float)(key - list[low]) / (list[high] - list[low]) * (high - low)) + low;
        comp++;
        printf("Step %d: low=%d(%d), high=%d(%d) -> j=%d (list[%d]=%d)\n",
            step++, low, list[low], high, list[high], j, j, list[j]);

        if (key > list[j]) low = j + 1;
        else if (key < list[j]) high = j - 1;
        else {
            low = j;
            break;
        }
    }

    comp++;
    if (list[low] == key) {
        printf("=> [탐색 성공] 인덱스: %d | 총 비교 횟수: %d회\n", low, comp);
    }
    else {
        printf("=> [탐색 실패] 종료 시점 low=%d, high=%d | 총 비교 횟수: %d회\n", low, high, comp);
    }
}

void array_search_menu() {
    int arr[MAX_SIZE], n, key, type;
    printf("\n[배열 탐색 모드] ※ 반드시 오름차순 정렬된 배열을 입력하세요!\n");
    n = input_numbers(arr);
    if (n <= 0) return;

    while (1) {
        printf("\n1: 이진 탐색 | 2: 보간 탐색 | 0: 이전 메뉴 -> 선택: ");
        scanf("%d", &type);
        if (type == 0) break;
        printf("찾을 key 값 입력: ");
        scanf("%d", &key);
        if (type == 1) run_binary_search(arr, n, key);
        else if (type == 2) run_interpol_search(arr, n, key);
    }
}

// =========================================================
// 2. 이진 탐색 트리 (BST) - 2D 피라미드 트리 출력 적용
// =========================================================
typedef struct BSTNode {
    int key;
    struct BSTNode* left, * right;
} BSTNode;

BSTNode* bst_new_node(int item) {
    BSTNode* temp = (BSTNode*)malloc(sizeof(BSTNode));
    temp->key = item;
    temp->left = temp->right = NULL;
    return temp;
}

BSTNode* bst_insert(BSTNode* node, int key) {
    if (node == NULL) return bst_new_node(key);
    if (key < node->key)
        node->left = bst_insert(node->left, key);
    else if (key > node->key)
        node->right = bst_insert(node->right, key);
    else
        printf("   (중복 키 %d 무시)\n", key);
    return node;
}

BSTNode* bst_min_value_node(BSTNode* node) {
    BSTNode* current = node;
    while (current->left != NULL) current = current->left;
    return current;
}

BSTNode* bst_max_value_node(BSTNode* node) {
    BSTNode* current = node;
    while (current->right != NULL) current = current->right;
    return current;
}

// succ_mode: 1 = 오른쪽 서브트리 최솟값(교재 기본), 2 = 왼쪽 서브트리 최댓값
BSTNode* bst_delete(BSTNode* root, int key, int succ_mode) {
    if (root == NULL) {
        printf("   [삭제 실패] %d가 트리에 없습니다.\n", key);
        return root;
    }
    if (key < root->key)
        root->left = bst_delete(root->left, key, succ_mode);
    else if (key > root->key)
        root->right = bst_delete(root->right, key, succ_mode);
    else {
        if (root->left == NULL) {
            BSTNode* temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL) {
            BSTNode* temp = root->left;
            free(root);
            return temp;
        }
        if (succ_mode == 1) {
            BSTNode* temp = bst_min_value_node(root->right);
            printf("   -> [차수 2 삭제] 오른쪽 최소 후계자 %d(으)로 대체\n", temp->key);
            root->key = temp->key;
            root->right = bst_delete(root->right, temp->key, succ_mode);
        }
        else {
            BSTNode* temp = bst_max_value_node(root->left);
            printf("   -> [차수 2 삭제] 왼쪽 최대 후계자 %d(으)로 대체\n", temp->key);
            root->key = temp->key;
            root->left = bst_delete(root->left, temp->key, succ_mode);
        }
    }
    return root;
}

void bst_preorder(BSTNode* root) {
    if (root) {
        printf("%d ", root->key);
        bst_preorder(root->left);
        bst_preorder(root->right);
    }
}

void bst_inorder(BSTNode* root) {
    if (root) {
        bst_inorder(root->left);
        printf("%d ", root->key);
        bst_inorder(root->right);
    }
}

void bst_postorder(BSTNode* root) {
    if (root) {
        bst_postorder(root->left);
        bst_postorder(root->right);
        printf("%d ", root->key);
    }
}

int bst_height(BSTNode* node) {
    if (!node) return 0;
    int l = bst_height(node->left);
    int r = bst_height(node->right);
    return (l > r ? l : r) + 1;
}

void bst_fill_canvas(BSTNode* root, char canvas[40][200], int r, int c, int gap) {
    if (!root) return;
    char buf[16];
    sprintf(buf, "%d", root->key);
    int len = (int)strlen(buf);
    for (int i = 0; i < len; i++) canvas[r][c - len / 2 + i] = buf[i];

    if (root->left) {
        for (int i = 1; i <= gap; i++) canvas[r + i][c - i] = '/';
        bst_fill_canvas(root->left, canvas, r + gap + 1, c - gap - 1, (gap + 1) / 2);
    }
    if (root->right) {
        for (int i = 1; i <= gap; i++) canvas[r + i][c + i] = '\\';
        bst_fill_canvas(root->right, canvas, r + gap + 1, c + gap + 1, (gap + 1) / 2);
    }
}

void bst_print_tree(BSTNode* root) {
    if (!root) {
        printf("(빈 트리)\n");
        return;
    }
    int h = bst_height(root);
    if (h > 6) {
        printf("(트리가 너무 깊어 2D 출력 생략)\n");
        return;
    }
    char canvas[40][200];
    memset(canvas, ' ', sizeof(canvas));
    int start_gap = (1 << (h - 1));
    int center = start_gap * 2 + 4;
    bst_fill_canvas(root, canvas, 0, center, start_gap);

    int max_row = 0;
    for (int i = 0; i < 40; i++) {
        int last = 199;
        while (last >= 0 && canvas[i][last] == ' ') last--;
        if (last >= 0) max_row = i;
    }
    for (int i = 0; i <= max_row; i++) {
        canvas[i][199] = '\0';
        int last = 198;
        while (last >= 0 && canvas[i][last] == ' ') canvas[i][last--] = '\0';
        printf("%s\n", canvas[i]);
    }
}

void bst_show_status(BSTNode* root) {
    printf("--------------------------------------------------\n");
    printf("전위(Pre) : "); bst_preorder(root); printf("\n");
    printf("중위(In)  : "); bst_inorder(root); printf("\n");
    printf("후위(Post): "); bst_postorder(root); printf("\n");
    printf("[트리 구조]\n\n");
    bst_print_tree(root);
    printf("\n--------------------------------------------------\n");
}

void bst_menu() {
    BSTNode* root = NULL;
    int cmd, val, arr[MAX_SIZE], n, succ_mode = 1;

    while (1) {
        printf("\n[BST 메뉴] 1: 일괄 삽입 | 2: 단일 삽입 | 3: 삭제 | 4: 초기화 | 0: 이전 -> 선택: ");
        scanf("%d", &cmd);
        if (cmd == 0) break;
        if (cmd == 1) {
            n = input_numbers(arr);
            for (int i = 0; i < n; i++) root = bst_insert(root, arr[i]);
            bst_show_status(root);
        }
        else if (cmd == 2) {
            printf("삽입할 키: ");
            scanf("%d", &val);
            root = bst_insert(root, val);
            bst_show_status(root);
        }
        else if (cmd == 3) {
            printf("삭제할 키: ");
            scanf("%d", &val);
            printf("후계자 규칙 (1: 오른쪽 최소[교재기본], 2: 왼쪽 최대): ");
            scanf("%d", &succ_mode);
            root = bst_delete(root, val, succ_mode);
            bst_show_status(root);
        }
        else if (cmd == 4) {
            root = NULL;
            printf("트리가 초기화되었습니다.\n");
        }
    }
}

// =========================================================
// 3. AVL 트리 - 2D 피라미드 트리 출력 & 회전별 트리 시각화
// =========================================================
typedef struct AVLNode {
    int key;
    struct AVLNode* left, * right;
} AVLNode;

int avl_get_height(AVLNode* node) {
    int height = 0;
    if (node != NULL)
        height = 1 + MAX(avl_get_height(node->left), avl_get_height(node->right));
    return height;
}

int avl_get_balance(AVLNode* node) {
    if (node == NULL) return 0;
    return avl_get_height(node->left) - avl_get_height(node->right);
}

AVLNode* rotate_right(AVLNode* parent) {
    AVLNode* child = parent->left;
    parent->left = child->right;
    child->right = parent;
    return child;
}

AVLNode* rotate_left(AVLNode* parent) {
    AVLNode* child = parent->right;
    parent->right = child->left;
    child->left = parent;
    return child;
}

AVLNode* avl_insert(AVLNode* node, int key, int* rotated_flag) {
    if (node == NULL) {
        AVLNode* temp = (AVLNode*)malloc(sizeof(AVLNode));
        temp->key = key;
        temp->left = temp->right = NULL;
        return temp;
    }

    if (key < node->key)
        node->left = avl_insert(node->left, key, rotated_flag);
    else if (key > node->key)
        node->right = avl_insert(node->right, key, rotated_flag);
    else
        return node;

    int balance = avl_get_balance(node);

    // LL 타입
    if (balance > 1 && key < node->left->key) {
        printf("   >>> [불균형 감지] 노드(%d) BF=%d -> LL 회전 (우회전) 수행!\n", node->key, balance);
        *rotated_flag = 1;
        return rotate_right(node);
    }
    // RR 타입
    if (balance < -1 && key > node->right->key) {
        printf("   >>> [불균형 감지] 노드(%d) BF=%d -> RR 회전 (좌회전) 수행!\n", node->key, balance);
        *rotated_flag = 1;
        return rotate_left(node);
    }
    // LR 타입
    if (balance > 1 && key > node->left->key) {
        printf("   >>> [불균형 감지] 노드(%d) BF=%d -> LR 회전 (좌회전 후 우회전) 수행!\n", node->key, balance);
        *rotated_flag = 1;
        node->left = rotate_left(node->left);
        return rotate_right(node);
    }
    // RL 타입
    if (balance < -1 && key < node->right->key) {
        printf("   >>> [불균형 감지] 노드(%d) BF=%d -> RL 회전 (우회전 후 좌회전) 수행!\n", node->key, balance);
        *rotated_flag = 1;
        node->right = rotate_right(node->right);
        return rotate_left(node);
    }

    return node;
}

void avl_preorder(AVLNode* root) {
    if (root) {
        printf("%d(BF=%d) ", root->key, avl_get_balance(root));
        avl_preorder(root->left);
        avl_preorder(root->right);
    }
}

void avl_fill_canvas(AVLNode* root, char canvas[40][200], int r, int c, int gap) {
    if (!root) return;
    char buf[24];
    sprintf(buf, "%d(%d)", root->key, avl_get_balance(root));
    int len = (int)strlen(buf);
    for (int i = 0; i < len; i++) canvas[r][c - len / 2 + i] = buf[i];

    if (root->left) {
        for (int i = 1; i <= gap; i++) canvas[r + i][c - i] = '/';
        avl_fill_canvas(root->left, canvas, r + gap + 1, c - gap - 1, (gap + 1) / 2);
    }
    if (root->right) {
        for (int i = 1; i <= gap; i++) canvas[r + i][c + i] = '\\';
        avl_fill_canvas(root->right, canvas, r + gap + 1, c + gap + 1, (gap + 1) / 2);
    }
}

void avl_print_tree(AVLNode* root) {
    if (!root) {
        printf("(빈 트리)\n");
        return;
    }
    int h = avl_get_height(root);
    if (h > 6) {
        printf("(트리가 너무 깊어 2D 출력 생략)\n");
        return;
    }
    char canvas[40][200];
    memset(canvas, ' ', sizeof(canvas));
    int start_gap = (1 << (h - 1)) + 1;
    int center = start_gap * 2 + 6;
    avl_fill_canvas(root, canvas, 0, center, start_gap);

    int max_row = 0;
    for (int i = 0; i < 40; i++) {
        int last = 199;
        while (last >= 0 && canvas[i][last] == ' ') last--;
        if (last >= 0) max_row = i;
    }
    for (int i = 0; i <= max_row; i++) {
        canvas[i][199] = '\0';
        int last = 198;
        while (last >= 0 && canvas[i][last] == ' ') canvas[i][last--] = '\0';
        printf("%s\n", canvas[i]);
    }
}

void avl_menu() {
    AVLNode* root = NULL;
    int arr[MAX_SIZE], n;
    printf("\n[AVL 트리 검산기] 삽입할 키들을 순서대로 입력하세요.\n");
    n = input_numbers(arr);
    if (n <= 0) return;

    for (int i = 0; i < n; i++) {
        int rotated = 0;
        printf("\n[Step %d] 키 %d 삽입:\n", i + 1, arr[i]);
        root = avl_insert(root, arr[i], &rotated);
        printf("   전위 순회: ");
        avl_preorder(root);
        printf("\n");
        if (rotated) {
            printf("   [회전 직후 트리 상태 - 표기법: 키(BF)]\n\n");
            avl_print_tree(root);
            printf("\n");
        }
    }
    printf("\n================ [최종 AVL 트리 구조] ================\n");
    printf("※ 표기법: 키(BF)\n\n");
    avl_print_tree(root);
    printf("\n======================================================\n");
}

// =========================================================
// 4. 2-3 트리 검산기 (상향식 분할 및 중간값 승격 추적)
// =========================================================
typedef struct Node23 {
    int keys[3];
    struct Node23* child[4];
    int num_keys;
    int is_leaf;
} Node23;

Node23* create_node23(int is_leaf) {
    Node23* node = (Node23*)malloc(sizeof(Node23));
    node->num_keys = 0;
    node->is_leaf = is_leaf;
    for (int i = 0; i < 4; i++) node->child[i] = NULL;
    return node;
}

Node23* insert23_rec(Node23* node, int key, int* promoted_key) {
    if (node->is_leaf) {
        int i = node->num_keys - 1;
        while (i >= 0 && key < node->keys[i]) {
            node->keys[i + 1] = node->keys[i];
            i--;
        }
        node->keys[i + 1] = key;
        node->num_keys++;

        if (node->num_keys == 3) {
            *promoted_key = node->keys[1];
            Node23* right_node = create_node23(1);
            right_node->keys[0] = node->keys[2];
            right_node->num_keys = 1;
            node->num_keys = 1;
            printf("   >>> [단말 분할] [%d, %d, %d] -> 승격: %d | 좌:[%d], 우:[%d]\n",
                node->keys[0], *promoted_key, right_node->keys[0],
                *promoted_key, node->keys[0], right_node->keys[0]);
            return right_node;
        }
        return NULL;
    }

    int idx = 0;
    while (idx < node->num_keys && key > node->keys[idx]) idx++;

    int sub_promoted = 0;
    Node23* new_child = insert23_rec(node->child[idx], key, &sub_promoted);

    if (new_child != NULL) {
        for (int i = node->num_keys; i > idx; i--) {
            node->keys[i] = node->keys[i - 1];
            node->child[i + 1] = node->child[i];
        }
        node->keys[idx] = sub_promoted;
        node->child[idx + 1] = new_child;
        node->num_keys++;

        if (node->num_keys == 3) {
            *promoted_key = node->keys[1];
            Node23* right_node = create_node23(0);
            right_node->keys[0] = node->keys[2];
            right_node->num_keys = 1;
            right_node->child[0] = node->child[2];
            right_node->child[1] = node->child[3];

            node->num_keys = 1;
            node->child[2] = node->child[3] = NULL;
            printf("   >>> [내부노드 분할] 승격: %d | 좌:[%d], 우:[%d]\n",
                *promoted_key, node->keys[0], right_node->keys[0]);
            return right_node;
        }
    }
    return NULL;
}

Node23* insert23(Node23* root, int key) {
    if (root == NULL) {
        root = create_node23(1);
        root->keys[0] = key;
        root->num_keys = 1;
        return root;
    }
    int promoted = 0;
    Node23* new_right = insert23_rec(root, key, &promoted);
    if (new_right != NULL) {
        Node23* new_root = create_node23(0);
        new_root->keys[0] = promoted;
        new_root->num_keys = 1;
        new_root->child[0] = root;
        new_root->child[1] = new_right;
        printf("   >>> [새 루트 생성] 루트: [%d]\n", promoted);
        return new_root;
    }
    return root;
}

void print_level23(Node23* root) {
    if (!root) return;
    Node23* q[200];
    int level[200];
    int front = 0, rear = 0;
    q[rear] = root; level[rear++] = 0;
    int cur_lvl = 0;
    printf("   Level 0: ");
    while (front < rear) {
        Node23* cur = q[front];
        int lvl = level[front++];
        if (lvl != cur_lvl) {
            cur_lvl = lvl;
            printf("\n   Level %d: ", cur_lvl);
        }
        printf("[");
        for (int i = 0; i < cur->num_keys; i++) {
            printf("%d%s", cur->keys[i], (i < cur->num_keys - 1) ? ", " : "");
        }
        printf("] ");
        if (!cur->is_leaf) {
            for (int i = 0; i <= cur->num_keys; i++) {
                if (cur->child[i]) {
                    q[rear] = cur->child[i];
                    level[rear++] = lvl + 1;
                }
            }
        }
    }
    printf("\n");
}

void tree23_menu() {
    Node23* root = NULL;
    int arr[MAX_SIZE], n;
    printf("\n[2-3 트리 검산기] 삽입할 키들을 순서대로 입력하세요.\n");
    n = input_numbers(arr);
    if (n <= 0) return;

    for (int i = 0; i < n; i++) {
        printf("\n[Step %d] 키 %d 삽입:\n", i + 1, arr[i]);
        root = insert23(root, arr[i]);
        print_level23(root);
    }
}

// =========================================================
// 5. 2-3-4 트리 검산기 (하향식 선제적 4-노드 분할 추적)
// =========================================================
typedef struct Node234 {
    int keys[3];
    struct Node234* child[4];
    int num_keys;
    int is_leaf;
} Node234;

Node234* create_node234(int is_leaf) {
    Node234* node = (Node234*)malloc(sizeof(Node234));
    node->num_keys = 0;
    node->is_leaf = is_leaf;
    for (int i = 0; i < 4; i++) node->child[i] = NULL;
    return node;
}

void split_child234(Node234* parent, int idx) {
    Node234* full = parent->child[idx];
    Node234* right = create_node234(full->is_leaf);
    int mid_key = full->keys[1];

    printf("   >>> [선제적 4-노드 분할] [%d, %d, %d] -> 중간키 %d 승격! 좌:[%d], 우:[%d]\n",
        full->keys[0], full->keys[1], full->keys[2],
        mid_key, full->keys[0], full->keys[2]);

    right->keys[0] = full->keys[2];
    right->num_keys = 1;

    if (!full->is_leaf) {
        right->child[0] = full->child[2];
        right->child[1] = full->child[3];
    }

    full->num_keys = 1;
    full->child[2] = full->child[3] = NULL;

    for (int i = parent->num_keys; i > idx; i--) {
        parent->keys[i] = parent->keys[i - 1];
        parent->child[i + 1] = parent->child[i];
    }
    parent->keys[idx] = mid_key;
    parent->child[idx + 1] = right;
    parent->num_keys++;
}

void insert_nonfull234(Node234* node, int key) {
    int i = node->num_keys - 1;
    if (node->is_leaf) {
        while (i >= 0 && key < node->keys[i]) {
            node->keys[i + 1] = node->keys[i];
            i--;
        }
        node->keys[i + 1] = key;
        node->num_keys++;
    }
    else {
        while (i >= 0 && key < node->keys[i]) i--;
        i++;
        if (node->child[i]->num_keys == 3) {
            split_child234(node, i);
            if (key > node->keys[i]) i++;
        }
        insert_nonfull234(node->child[i], key);
    }
}

Node234* insert234(Node234* root, int key) {
    if (root == NULL) {
        root = create_node234(1);
        root->keys[0] = key;
        root->num_keys = 1;
        return root;
    }
    if (root->num_keys == 3) {
        Node234* new_root = create_node234(0);
        new_root->child[0] = root;
        split_child234(new_root, 0);
        insert_nonfull234(new_root, key);
        return new_root;
    }
    insert_nonfull234(root, key);
    return root;
}

void print_level234(Node234* root) {
    if (!root) return;
    Node234* q[200];
    int level[200];
    int front = 0, rear = 0;
    q[rear] = root; level[rear++] = 0;
    int cur_lvl = 0;
    printf("   Level 0: ");
    while (front < rear) {
        Node234* cur = q[front];
        int lvl = level[front++];
        if (lvl != cur_lvl) {
            cur_lvl = lvl;
            printf("\n   Level %d: ", cur_lvl);
        }
        printf("[");
        for (int i = 0; i < cur->num_keys; i++) {
            printf("%d%s", cur->keys[i], (i < cur->num_keys - 1) ? ", " : "");
        }
        printf("] ");
        if (!cur->is_leaf) {
            for (int i = 0; i <= cur->num_keys; i++) {
                if (cur->child[i]) {
                    q[rear] = cur->child[i];
                    level[rear++] = lvl + 1;
                }
            }
        }
    }
    printf("\n");
}

void tree234_menu() {
    Node234* root = NULL;
    int arr[MAX_SIZE], n;
    printf("\n[2-3-4 트리 검산기] 삽입할 키들을 순서대로 입력하세요.\n");
    n = input_numbers(arr);
    if (n <= 0) return;

    for (int i = 0; i < n; i++) {
        printf("\n[Step %d] 키 %d 삽입:\n", i + 1, arr[i]);
        root = insert234(root, arr[i]);
        print_level234(root);
    }
}

// =========================================================
// 메인 메뉴
// =========================================================
int main() {
    int menu;
    while (1) {
        printf("\n=== [2371214 이지형 기말고사 검산기: 탐색 완전판] ===\n");
        printf("   1. 배열 탐색 (이진 탐색 / 보간 탐색)\n");
        printf("   2. 이진 탐색 트리 (BST - 삽입 / 삭제 / 2D 트리)\n");
        printf("   3. AVL 트리 (삽입 / 회전 추적 / 2D 트리)\n");
        printf("   4. 2-3 트리 (상향식 분할 및 승격 추적)\n");
        printf("   5. 2-3-4 트리 (하향식 선제적 분할 추적)\n");
        printf("   0. 프로그램 종료\n");
        printf("=====================================================\n");
        printf("메뉴를 선택하시오 : ");
        scanf("%d", &menu);

        switch (menu) {
        case 1: array_search_menu(); break;
        case 2: bst_menu(); break;
        case 3: avl_menu(); break;
        case 4: tree23_menu(); break;
        case 5: tree234_menu(); break;
        case 0: printf("프로그램을 종료합니다.\n"); return 0;
        default: printf("잘못된 선택입니다.\n");
        }
    }
}