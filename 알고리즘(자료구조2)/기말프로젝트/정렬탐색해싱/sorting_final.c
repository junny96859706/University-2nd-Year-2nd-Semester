#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define TEST_SIZE 100000
#define SWAP(x, y, t) ((t) = (x), (x) = (y), (y) = (t))

// 비교 횟수 및 이동(대입) 횟수 전역 카운터
long long comp_cnt = 0;
long long move_cnt = 0;

void reset_counts() {
    comp_cnt = 0;
    move_cnt = 0;
}

void print_counts() {
    printf("--------------------------------------------------\n");
    printf("[성능 카운트] 총 비교 횟수: %lld회 | 총 이동(대입) 횟수: %lld회\n", comp_cnt, move_cnt);
    printf("--------------------------------------------------\n");
}

void print_array(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void copy_array(int dest[], int src[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

// =========================================================
// 1. 선택 정렬 (Selection Sort)
// =========================================================
void selection_sort(int list[], int n, char order, int step) {
    int i, j, least, temp;
    reset_counts();

    for (i = 0; i < n - 1; i++) {
        least = i;
        for (j = i + 1; j < n; j++) {
            comp_cnt++;
            if (order == 'i') {
                if (list[j] < list[least]) least = j;
            }
            else if (order == 'd') {
                if (list[j] > list[least]) least = j;
            }
        }
        // 교재 기준: SWAP 시 이동 3회
        SWAP(list[i], list[least], temp);
        move_cnt += 3;

        if (step) {
            printf("PASS %d: ", i + 1);
            print_array(list, n);
        }
    }
}

// =========================================================
// 2. 삽입 정렬 (Insertion Sort)
// =========================================================
void insertion_sort(int list[], int n, char order, int step) {
    int i, j, key;
    reset_counts();

    for (i = 1; i < n; i++) {
        key = list[i];
        move_cnt++; // key 변수로 이동 1회

        if (order == 'i') {
            for (j = i - 1; j >= 0; j--) {
                comp_cnt++;
                if (list[j] > key) {
                    list[j + 1] = list[j];
                    move_cnt++;
                }
                else break;
            }
        }
        else if (order == 'd') {
            for (j = i - 1; j >= 0; j--) {
                comp_cnt++;
                if (list[j] < key) {
                    list[j + 1] = list[j];
                    move_cnt++;
                }
                else break;
            }
        }

        list[j + 1] = key;
        move_cnt++; // key 제자리 삽입 1회

        if (step) {
            printf("PASS %d (key=%d): ", i, key);
            print_array(list, n);
        }
    }
}

// =========================================================
// 3. 버블 정렬 (Bubble Sort - 일반 & 조기종료 옵션)
// =========================================================
void bubble_sort(int list[], int n, char order, int step, int early_exit) {
    int i, j, temp, swapped;
    reset_counts();

    for (i = n - 1; i > 0; i--) {
        swapped = 0;
        for (j = 0; j < i; j++) {
            comp_cnt++;
            if (order == 'i') {
                if (list[j] > list[j + 1]) {
                    SWAP(list[j], list[j + 1], temp);
                    move_cnt += 3;
                    swapped = 1;
                }
            }
            else if (order == 'd') {
                if (list[j] < list[j + 1]) {
                    SWAP(list[j], list[j + 1], temp);
                    move_cnt += 3;
                    swapped = 1;
                }
            }
        }

        if (step) {
            printf("PASS %d: ", n - i);
            print_array(list, n);
        }

        if (early_exit && !swapped) {
            if (step) printf("-> 교환이 발생하지 않아 조기 종료!\n");
            break;
        }
    }
}

// =========================================================
// 4. 쉘 정렬 (Shell Sort)
// =========================================================
void inc_insertion_sort(int list[], int first, int last, int gap, char order) {
    int i, j, key;

    for (i = first + gap; i <= last; i = i + gap) {
        key = list[i];
        move_cnt++;

        if (order == 'i') {
            for (j = i - gap; j >= first; j = j - gap) {
                comp_cnt++;
                if (key < list[j]) {
                    list[j + gap] = list[j];
                    move_cnt++;
                }
                else break;
            }
        }
        else if (order == 'd') {
            for (j = i - gap; j >= first; j = j - gap) {
                comp_cnt++;
                if (key > list[j]) {
                    list[j + gap] = list[j];
                    move_cnt++;
                }
                else break;
            }
        }

        list[j + gap] = key;
        move_cnt++;
    }
}

void shell_sort(int list[], int n, char order, int step) {
    int i, gap;
    int pass = 1;
    reset_counts();

    for (gap = n / 2; gap > 0; gap = gap / 2) {
        if ((gap % 2) == 0) gap++;
        for (i = 0; i < gap; i++) {
            inc_insertion_sort(list, i, n - 1, gap, order);
        }

        if (step) {
            printf("PASS %d (gap=%d): ", pass++, gap);
            print_array(list, n);
        }
    }
}

// =========================================================
// 5. 합병 정렬 (Merge Sort - 전체 배열 상태 동시 출력 보강)
// =========================================================
void merge(int list[], int left, int mid, int right, int total_n, char order, int step) {
    int i, j, k, l;
    int* sorted = (int*)malloc(sizeof(int) * (right + 1));
    i = left; j = mid + 1; k = left;

    while (i <= mid && j <= right) {
        comp_cnt++;
        if (order == 'i') {
            if (list[i] <= list[j]) {
                sorted[k++] = list[i++];
                move_cnt++;
            }
            else {
                sorted[k++] = list[j++];
                move_cnt++;
            }
        }
        else if (order == 'd') {
            if (list[i] >= list[j]) {
                sorted[k++] = list[i++];
                move_cnt++;
            }
            else {
                sorted[k++] = list[j++];
                move_cnt++;
            }
        }
    }

    if (i > mid) {
        for (l = j; l <= right; l++) {
            sorted[k++] = list[l];
            move_cnt++;
        }
    }
    else {
        for (l = i; l <= mid; l++) {
            sorted[k++] = list[l];
            move_cnt++;
        }
    }

    for (l = left; l <= right; l++) {
        list[l] = sorted[l];
        move_cnt++;
    }

    free(sorted);

    if (step) {
        printf("merge [%d~%d] (mid=%d) -> 전체: ", left, right, mid);
        print_array(list, total_n);
    }
}

void merge_sort(int list[], int left, int right, int total_n, char order, int step) {
    int mid;
    if (left < right) {
        mid = (left + right) / 2;
        merge_sort(list, left, mid, total_n, order, step);
        merge_sort(list, mid + 1, right, total_n, order, step);
        merge(list, left, mid, right, total_n, order, step);
    }
}

// =========================================================
// 6. 히프 정렬 (Heap Sort - 삭제 직후 힙 트리 상태 출력 보강)
// =========================================================
typedef struct {
    int key;
} heap_element;

typedef struct {
    heap_element* heap;
    int heap_size;
} HeapType;

HeapType* create_heap(int max_n) {
    HeapType* h = (HeapType*)malloc(sizeof(HeapType));
    h->heap = (heap_element*)malloc(sizeof(heap_element) * (max_n + 1));
    return h;
}

void init_heap(HeapType* h) {
    h->heap_size = 0;
}

void print_heap_tree(HeapType* h) {
    printf("   [현재 히프 배열(1~%d)]: ", h->heap_size);
    for (int i = 1; i <= h->heap_size; i++) {
        printf("%d ", h->heap[i].key);
    }
    printf("\n");
}

void insert_heap(HeapType* h, heap_element item, char order) {
    int i;
    i = ++(h->heap_size);
    move_cnt++;

    if (order == 'i') {
        while (i != 1) {
            comp_cnt++;
            if (item.key > h->heap[i / 2].key) {
                h->heap[i] = h->heap[i / 2];
                move_cnt++;
                i /= 2;
            }
            else break;
        }
    }
    else if (order == 'd') {
        while (i != 1) {
            comp_cnt++;
            if (item.key < h->heap[i / 2].key) {
                h->heap[i] = h->heap[i / 2];
                move_cnt++;
                i /= 2;
            }
            else break;
        }
    }
    h->heap[i] = item;
    move_cnt++;
}

heap_element delete_heap(HeapType* h, char order) {
    int parent, child;
    heap_element item, temp;

    item = h->heap[1];
    temp = h->heap[(h->heap_size)--];
    move_cnt += 2;
    parent = 1;
    child = 2;

    while (child <= h->heap_size) {
        if (order == 'i') {
            if (child < h->heap_size) {
                comp_cnt++;
                if (h->heap[child].key < h->heap[child + 1].key) child++;
            }
            comp_cnt++;
            if (temp.key >= h->heap[child].key) break;
        }
        else if (order == 'd') {
            if (child < h->heap_size) {
                comp_cnt++;
                if (h->heap[child].key > h->heap[child + 1].key) child++;
            }
            comp_cnt++;
            if (temp.key <= h->heap[child].key) break;
        }

        h->heap[parent] = h->heap[child];
        move_cnt++;
        parent = child;
        child *= 2;
    }
    h->heap[parent] = temp;
    move_cnt++;
    return item;
}

void heap_sort(int arr[], int n, char order, int step) {
    int i;
    HeapType* h;
    heap_element item;
    reset_counts();

    h = create_heap(n);
    init_heap(h);

    for (i = 0; i < n; i++) {
        item.key = arr[i];
        insert_heap(h, item, order);
    }

    if (step) {
        printf("[초기 %s 히프 구성 완료]\n", (order == 'i') ? "최대(Max)" : "최소(Min)");
        print_heap_tree(h);
    }

    for (i = (n - 1); i >= 0; i--) {
        arr[i] = delete_heap(h, order).key;
        move_cnt++;

        if (step) {
            printf("PASS %d (추출=%d) -> 결과배열: ", n - i, arr[i]);
            print_array(arr, n);
            if (h->heap_size > 0) {
                print_heap_tree(h);
            }
        }
    }

    free(h->heap);
    free(h);
}

// =========================================================
// 7. 퀵 정렬 (Quick Sort - 피벗 위치 선택: 1=left, 2=mid, 3=right)
// =========================================================
int partition(int list[], int left, int right, char order, int step, int pivot_mode) {
    int pivot, temp;
    int low, high;

    // 피벗 위치 선택 시 맨 왼쪽(left)과 자리 바꾼 뒤 교재 표준 Hoare 파티션 수행
    if (pivot_mode == 2) {
        int mid = (left + right) / 2;
        SWAP(list[left], list[mid], temp);
        move_cnt += 3;
    }
    else if (pivot_mode == 3) {
        SWAP(list[left], list[right], temp);
        move_cnt += 3;
    }

    low = left;
    high = right + 1;
    pivot = list[left];
    move_cnt++;

    do {
        if (order == 'i') {
            do {
                low++;
                if (low <= right) comp_cnt++;
            } while (low <= right && list[low] < pivot);

            do {
                high--;
                if (high >= left) comp_cnt++;
            } while (high >= left && list[high] > pivot);
        }
        else if (order == 'd') {
            do {
                low++;
                if (low <= right) comp_cnt++;
            } while (low <= right && list[low] > pivot);

            do {
                high--;
                if (high >= left) comp_cnt++;
            } while (high >= left && list[high] < pivot);
        }

        if (low < high) {
            SWAP(list[low], list[high], temp);
            move_cnt += 3;
        }
    } while (low < high);

    SWAP(list[left], list[high], temp);
    move_cnt += 3;

    if (step) {
        printf("partition [%d~%d] pivot=%d (확정 idx=%d): ", left, right, pivot, high);
        for (int i = left; i <= right; i++) {
            printf("%d ", list[i]);
        }
        printf("\n");
    }

    return high;
}

void quick_sort(int list[], int left, int right, char order, int step, int pivot_mode) {
    if (left < right) {
        int q = partition(list, left, right, order, step, pivot_mode);
        quick_sort(list, left, q - 1, order, step, pivot_mode);
        quick_sort(list, q + 1, right, order, step, pivot_mode);
    }
}

// =========================================================
// 8. 기수 정렬 (Radix Sort - 자릿수 자동 계산)
// =========================================================
#define MAX_QUEUE_SIZE 100001
#define BUCKETS 10

typedef int element;
typedef struct {
    element data[MAX_QUEUE_SIZE];
    int front, rear;
} QueueType;

void init_queue(QueueType* q) {
    q->front = q->rear = 0;
}

int is_empty(QueueType* q) {
    return (q->front == q->rear);
}

int is_full(QueueType* q) {
    return ((q->rear + 1) % MAX_QUEUE_SIZE == q->front);
}

void enqueue(QueueType* q, element item) {
    if (is_full(q)) {
        fprintf(stderr, "큐 포화 오류\n");
        exit(1);
    }
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->data[q->rear] = item;
}

element dequeue(QueueType* q) {
    if (is_empty(q)) {
        fprintf(stderr, "큐 공백 오류\n");
        exit(1);
    }
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    return q->data[q->front];
}

int get_max_digits(int list[], int n) {
    int max_val = list[0];
    for (int i = 1; i < n; i++) {
        if (list[i] > max_val) max_val = list[i];
    }
    int digits = 0;
    if (max_val == 0) return 1;
    while (max_val > 0) {
        digits++;
        max_val /= 10;
    }
    return digits;
}

void radix_sort(int list[], int n, char order, int step) {
    int i, b, d, factor = 1;
    int digits = get_max_digits(list, n);
    reset_counts();

    QueueType* queues = (QueueType*)malloc(sizeof(QueueType) * BUCKETS);
    for (b = 0; b < BUCKETS; b++) init_queue(&queues[b]);

    for (d = 0; d < digits; d++) {
        for (i = 0; i < n; i++) {
            enqueue(&queues[(list[i] / factor) % 10], list[i]);
            move_cnt++;
        }

        if (order == 'i') {
            for (b = i = 0; b < BUCKETS; b++) {
                while (!is_empty(&queues[b])) {
                    list[i++] = dequeue(&queues[b]);
                    move_cnt++;
                }
            }
        }
        else if (order == 'd') {
            i = 0;
            for (b = BUCKETS - 1; b >= 0; b--) {
                while (!is_empty(&queues[b])) {
                    list[i++] = dequeue(&queues[b]);
                    move_cnt++;
                }
            }
        }

        factor *= 10;

        if (step) {
            printf("PASS %d (%d의 자리): ", d + 1, factor / 10);
            print_array(list, n);
        }
    }

    free(queues);
}

// =========================================================
// 9. 라이브러리 qsort 함수
// =========================================================
int compare_inc(const void* arg1, const void* arg2) {
    comp_cnt++;
    if (*(int*)arg1 > *(int*)arg2) return 1;
    else if (*(int*)arg1 == *(int*)arg2) return 0;
    else return -1;
}

int compare_dec(const void* arg1, const void* arg2) {
    comp_cnt++;
    if (*(int*)arg1 < *(int*)arg2) return 1;
    else if (*(int*)arg1 == *(int*)arg2) return 0;
    else return -1;
}

void library_qsort(int list[], int n, char order) {
    reset_counts();
    if (order == 'i') {
        qsort((void*)list, (size_t)n, sizeof(int), compare_inc);
    }
    else if (order == 'd') {
        qsort((void*)list, (size_t)n, sizeof(int), compare_dec);
    }
}

// =========================================================
// 10만 개 랜덤데이터 실행 시간 비교
// =========================================================
void compare_time(char order) {
    int* orig = (int*)malloc(sizeof(int) * TEST_SIZE);
    int* temp_arr = (int*)malloc(sizeof(int) * TEST_SIZE);
    clock_t start, end;

    if (orig == NULL || temp_arr == NULL) {
        printf("메모리 할당 실패!\n");
        return;
    }

    srand((unsigned int)time(NULL));
    for (int i = 0; i < TEST_SIZE; i++) {
        orig[i] = rand() % 10000;
    }

    printf("\n[%d개 랜덤 데이터 정렬 실행 시간 비교 (%s)]\n",
        TEST_SIZE, (order == 'i') ? "오름차순" : "내림차순");
    printf("--------------------------------------------------\n");

    copy_array(temp_arr, orig, TEST_SIZE);
    start = clock();
    selection_sort(temp_arr, TEST_SIZE, order, 0);
    end = clock();
    printf("선택 정렬 (Selection Sort) : %.4f 초\n", (double)(end - start) / CLOCKS_PER_SEC);

    copy_array(temp_arr, orig, TEST_SIZE);
    start = clock();
    insertion_sort(temp_arr, TEST_SIZE, order, 0);
    end = clock();
    printf("삽입 정렬 (Insertion Sort) : %.4f 초\n", (double)(end - start) / CLOCKS_PER_SEC);

    copy_array(temp_arr, orig, TEST_SIZE);
    start = clock();
    bubble_sort(temp_arr, TEST_SIZE, order, 0, 0);
    end = clock();
    printf("버블 정렬 (Bubble Sort)    : %.4f 초\n", (double)(end - start) / CLOCKS_PER_SEC);

    copy_array(temp_arr, orig, TEST_SIZE);
    start = clock();
    shell_sort(temp_arr, TEST_SIZE, order, 0);
    end = clock();
    printf("쉘 정렬   (Shell Sort)     : %.4f 초\n", (double)(end - start) / CLOCKS_PER_SEC);

    copy_array(temp_arr, orig, TEST_SIZE);
    start = clock();
    merge_sort(temp_arr, 0, TEST_SIZE - 1, TEST_SIZE, order, 0);
    end = clock();
    printf("합병 정렬 (Merge Sort)     : %.4f 초\n", (double)(end - start) / CLOCKS_PER_SEC);

    copy_array(temp_arr, orig, TEST_SIZE);
    start = clock();
    heap_sort(temp_arr, TEST_SIZE, order, 0);
    end = clock();
    printf("히프 정렬 (Heap Sort)      : %.4f 초\n", (double)(end - start) / CLOCKS_PER_SEC);

    copy_array(temp_arr, orig, TEST_SIZE);
    start = clock();
    quick_sort(temp_arr, 0, TEST_SIZE - 1, order, 0, 1);
    end = clock();
    printf("퀵 정렬   (Quick Sort)     : %.4f 초\n", (double)(end - start) / CLOCKS_PER_SEC);

    copy_array(temp_arr, orig, TEST_SIZE);
    start = clock();
    radix_sort(temp_arr, TEST_SIZE, order, 0);
    end = clock();
    printf("기수 정렬 (Radix Sort)     : %.4f 초\n", (double)(end - start) / CLOCKS_PER_SEC);

    copy_array(temp_arr, orig, TEST_SIZE);
    start = clock();
    library_qsort(temp_arr, TEST_SIZE, order);
    end = clock();
    printf("qsort함수 (Library qsort)  : %.4f 초\n", (double)(end - start) / CLOCKS_PER_SEC);

    printf("--------------------------------------------------\n");

    free(orig);
    free(temp_arr);
}

// ---------------------------------------------------------
// 표준 입력 함수 ('=' 나올 때까지 최대 100개 입력)
// ---------------------------------------------------------
int input_data(int arr[]) {
    int n = 0;
    char ch;

    printf("숫자 입력 (공백 구분, 끝은 '=' 입력): ");
    while (n < MAX_SIZE && scanf("%d", &arr[n]) == 1) {
        n++;
    }

    if (scanf(" %c", &ch) != 1 || ch != '=') {
        printf("입력 오류! 숫자를 입력한 뒤 마지막에 '='를 입력하세요.\n");
        while (getchar() != '\n' && !feof(stdin));
        return -1;
    }

    return n;
}

// ---------------------------------------------------------
// 메뉴 출력 함수
// ---------------------------------------------------------
void show_menu() {
    printf("\n=== [기말고사 검산기: 정렬 완전판] ===\n");
    printf("   선택 정렬 : s\n");
    printf("   삽입 정렬 : i\n");
    printf("   버블 정렬 : b (조기종료 버블: e)\n");
    printf("   합병 정렬 : m\n");
    printf("   히프 정렬 : h\n");
    printf("   기수 정렬 : r\n");
    printf("   퀵 정렬   : q\n");
    printf("   쉘 정렬   : l\n");
    printf("   qsort함수 : t\n");
    printf("   10만개비교: p\n");
    printf("프로그램 종료: x\n");
    printf("======================================\n");
    printf("원하는 정렬을 선택하시오 : ");
}

int main() {
    char menu, order, reuse;
    int n = 0, last_n = 0;
    int pivot_mode = 1;
    int arr[MAX_SIZE];
    int last_arr[MAX_SIZE];

    while (1) {
        show_menu();
        scanf(" %c", &menu);

        if (menu == 'x' || menu == 'X') {
            printf("프로그램을 종료합니다.\n");
            break;
        }

        if (menu != 's' && menu != 'i' && menu != 'b' && menu != 'e' &&
            menu != 'm' && menu != 'h' && menu != 'r' && menu != 'q' &&
            menu != 'l' && menu != 't' && menu != 'p') {
            printf("잘못된 메뉴 선택입니다.\n");
            continue;
        }

        printf("차순 선택 (오름차순: i, 내림차순: d) : ");
        scanf(" %c", &order);

        if (order != 'i' && order != 'd') {
            printf("잘못된 차순입니다.\n");
            continue;
        }

        if (menu == 'p') {
            compare_time(order);
            continue;
        }

        if (menu == 'q') {
            printf("퀵 정렬 피벗 선택 (1: 맨왼쪽[기본], 2: 중간, 3: 맨오른쪽) : ");
            scanf("%d", &pivot_mode);
            if (pivot_mode < 1 || pivot_mode > 3) pivot_mode = 1;
        }

        // 직전 입력 데이터가 있을 경우 재사용 여부 확인 (시험 시간 단축용)
        if (last_n > 0) {
            printf("직전 데이터 재사용? (y: 재사용 / n: 새로 입력) : ");
            scanf(" %c", &reuse);
            if (reuse == 'y' || reuse == 'Y') {
                n = last_n;
                copy_array(arr, last_arr, n);
            }
            else {
                n = input_data(arr);
                if (n > 0) {
                    last_n = n;
                    copy_array(last_arr, arr, n);
                }
            }
        }
        else {
            n = input_data(arr);
            if (n > 0) {
                last_n = n;
                copy_array(last_arr, arr, n);
            }
        }

        if (n <= 0) continue;

        printf("\n[입력된 원본 자료]\n");
        print_array(arr, n);

        printf("\n[정렬 수행 과정]\n");
        switch (menu) {
        case 's': selection_sort(arr, n, order, 1); break;
        case 'i': insertion_sort(arr, n, order, 1); break;
        case 'b': bubble_sort(arr, n, order, 1, 0); break;
        case 'e': bubble_sort(arr, n, order, 1, 1); break;
        case 'l': shell_sort(arr, n, order, 1);     break;
        case 'h': heap_sort(arr, n, order, 1);      break;
        case 'm': reset_counts(); merge_sort(arr, 0, n - 1, n, order, 1); break;
        case 'q': reset_counts(); quick_sort(arr, 0, n - 1, order, 1, pivot_mode); break;
        case 'r': radix_sort(arr, n, order, 1);     break;
        case 't': library_qsort(arr, n, order);     break;
        }

        printf("\n[최종 정렬 결과]\n");
        print_array(arr, n);
        print_counts();
    }

    return 0;
}