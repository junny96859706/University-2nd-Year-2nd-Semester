#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 50
#define TEST_SIZE 100000
#define SWAP(x, y, t) ((t) = (x), (x) = (y), (y) = (t))

// 배열 출력 함수
void print_array(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// =========================================================
// 1. 선택 정렬
// =========================================================
void selection_sort(int list[], int n, char order, int step) {
    int i, j, least, temp;

    for (i = 0; i < n - 1; i++) {
        least = i;
        for (j = i + 1; j < n; j++) {
            if (order == 'i') {
                if (list[j] < list[least]) least = j;
            }
            else if (order == 'd') {
                if (list[j] > list[least]) least = j;
            }
        }
        SWAP(list[i], list[least], temp);

        if (step) {
            printf("step %d: ", i + 1);
            print_array(list, n);
        }
    }
}

// =========================================================
// 2. 삽입 정렬
// =========================================================
void insertion_sort(int list[], int n, char order, int step) {
    int i, j, key;

    for (i = 1; i < n; i++) {
        key = list[i];

        if (order == 'i') {
            for (j = i - 1; j >= 0 && list[j] > key; j--) {
                list[j + 1] = list[j];
            }
        }
        else if (order == 'd') {
            for (j = i - 1; j >= 0 && list[j] < key; j--) {
                list[j + 1] = list[j];
            }
        }

        list[j + 1] = key;

        if (step) {
            printf("step %d: ", i);
            print_array(list, n);
        }
    }
}

// =========================================================
// 3. 버블 정렬
// =========================================================
void bubble_sort(int list[], int n, char order, int step) {
    int i, j, temp;

    for (i = n - 1; i > 0; i--) {
        for (j = 0; j < i; j++) {
            if (order == 'i') {
                if (list[j] > list[j + 1]) {
                    SWAP(list[j], list[j + 1], temp);
                }
            }
            else if (order == 'd') {
                if (list[j] < list[j + 1]) {
                    SWAP(list[j], list[j + 1], temp);
                }
            }
        }

        if (step) {
            printf("step %d: ", n - i);
            print_array(list, n);
        }
    }
}

// =========================================================
// 4. 쉘 정렬
// =========================================================
void inc_insertion_sort(int list[], int first, int last, int gap, char order) {
    int i, j, key;

    for (i = first + gap; i <= last; i = i + gap) {
        key = list[i];

        if (order == 'i') {
            for (j = i - gap; j >= first && key < list[j]; j = j - gap) {
                list[j + gap] = list[j];
            }
        }
        else if (order == 'd') {
            for (j = i - gap; j >= first && key > list[j]; j = j - gap) {
                list[j + gap] = list[j];
            }
        }

        list[j + gap] = key;
    }
}

void shell_sort(int list[], int n, char order, int step) {
    int i, gap;
    int pass = 1;

    for (gap = n / 2; gap > 0; gap = gap / 2) {
        if ((gap % 2) == 0) gap++;
        for (i = 0; i < gap; i++) {
            inc_insertion_sort(list, i, n - 1, gap, order);
        }

        if (step) {
            printf("step %d (gap=%d): ", pass++, gap);
            print_array(list, n);
        }
    }
}

// =========================================================
// 5. 합병 정렬
// =========================================================
void merge(int list[], int left, int mid, int right, char order, int step) {
    int i, j, k, l;
    int* sorted = (int*)malloc(sizeof(int) * (right + 1));
    i = left; j = mid + 1; k = left;

    while (i <= mid && j <= right) {
        if (order == 'i') {
            if (list[i] <= list[j])
                sorted[k++] = list[i++];
            else
                sorted[k++] = list[j++];
        }
        else if (order == 'd') {
            if (list[i] >= list[j])
                sorted[k++] = list[i++];
            else
                sorted[k++] = list[j++];
        }
    }

    if (i > mid) {
        for (l = j; l <= right; l++)
            sorted[k++] = list[l];
    }
    else {
        for (l = i; l <= mid; l++)
            sorted[k++] = list[l];
    }

    for (l = left; l <= right; l++) {
        list[l] = sorted[l];
    }

    free(sorted);

    if (step) {
        printf("merge [%d~%d]: ", left, right);
        for (l = left; l <= right; l++) {
            printf("%d ", list[l]);
        }
        printf("\n");
    }
}

void merge_sort(int list[], int left, int right, char order, int step) {
    int mid;
    if (left < right) {
        mid = (left + right) / 2;
        merge_sort(list, left, mid, order, step);
        merge_sort(list, mid + 1, right, order, step);
        merge(list, left, mid, right, order, step);
    }
}

// =========================================================
// 6. 히프 정렬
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

void insert_heap(HeapType* h, heap_element item, char order) {
    int i;
    i = ++(h->heap_size);

    if (order == 'i') {
        while ((i != 1) && (item.key > h->heap[i / 2].key)) {
            h->heap[i] = h->heap[i / 2];
            i /= 2;
        }
    }
    else if (order == 'd') {
        while ((i != 1) && (item.key < h->heap[i / 2].key)) {
            h->heap[i] = h->heap[i / 2];
            i /= 2;
        }
    }
    h->heap[i] = item;
}

heap_element delete_heap(HeapType* h, char order) {
    int parent, child;
    heap_element item, temp;

    item = h->heap[1];
    temp = h->heap[(h->heap_size)--];
    parent = 1;
    child = 2;

    while (child <= h->heap_size) {
        if (order == 'i') {
            if ((child < h->heap_size) && (h->heap[child].key < h->heap[child + 1].key))
                child++;
            if (temp.key >= h->heap[child].key) break;
        }
        else if (order == 'd') {
            if ((child < h->heap_size) && (h->heap[child].key > h->heap[child + 1].key))
                child++;
            if (temp.key <= h->heap[child].key) break;
        }

        h->heap[parent] = h->heap[child];
        parent = child;
        child *= 2;
    }
    h->heap[parent] = temp;
    return item;
}

void heap_sort(int arr[], int n, char order, int step) {
    int i;
    HeapType* h;
    heap_element item;

    h = create_heap(n);
    init_heap(h);

    for (i = 0; i < n; i++) {
        item.key = arr[i];
        insert_heap(h, item, order);
    }

    for (i = (n - 1); i >= 0; i--) {
        arr[i] = delete_heap(h, order).key;

        if (step) {
            printf("step %d: ", n - i);
            print_array(arr, n);
        }
    }

    free(h->heap);
    free(h);
}

// =========================================================
// 7. 퀵 정렬
// =========================================================
int partition(int list[], int left, int right, char order, int step) {
    int pivot, temp;
    int low, high;

    low = left;
    high = right + 1;
    pivot = list[left];

    do {
        if (order == 'i') {
            do {
                low++;
            } while (low <= right && list[low] < pivot);

            do {
                high--;
            } while (high >= left && list[high] > pivot);
        }
        else if (order == 'd') {
            do {
                low++;
            } while (low <= right && list[low] > pivot);

            do {
                high--;
            } while (high >= left && list[high] < pivot);
        }

        if (low < high) SWAP(list[low], list[high], temp);
    } while (low < high);

    SWAP(list[left], list[high], temp);

    if (step) {
        printf("pivot=%d (pos %d): ", pivot, high);
        for (int i = left; i <= right; i++) {
            printf("%d ", list[i]);
        }
        printf("\n");
    }

    return high;
}

void quick_sort(int list[], int left, int right, char order, int step) {
    if (left < right) {
        int q = partition(list, left, right, order, step);
        quick_sort(list, left, q - 1, order, step);
        quick_sort(list, q + 1, right, order, step);
    }
}

// =========================================================
// 8. 기수 정렬
// =========================================================
#define MAX_QUEUE_SIZE 100001
#define BUCKETS 10
#define DIGITS  4

typedef int element;
typedef struct {
    element data[MAX_QUEUE_SIZE];
    int front, rear;
} QueueType;

void error(char* message) {
    fprintf(stderr, "%s\n", message);
    exit(1);
}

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
    if (is_full(q))
        error("큐가 포화상태입니다");
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->data[q->rear] = item;
}

element dequeue(QueueType* q) {
    if (is_empty(q))
        error("큐가 공백상태입니다");
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    return q->data[q->front];
}

void radix_sort(int list[], int n, char order, int step) {
    int i, b, d, factor = 1;
    // 10만 개 테스트 시 스택 오버플로우 방지를 위해 동적 할당
    QueueType* queues = (QueueType*)malloc(sizeof(QueueType) * BUCKETS);

    for (b = 0; b < BUCKETS; b++) init_queue(&queues[b]);

    for (d = 0; d < DIGITS; d++) {
        for (i = 0; i < n; i++) {
            enqueue(&queues[(list[i] / factor) % 10], list[i]);
        }

        if (order == 'i') {
            for (b = i = 0; b < BUCKETS; b++) {
                while (!is_empty(&queues[b])) {
                    list[i++] = dequeue(&queues[b]);
                }
            }
        }
        else if (order == 'd') {
            i = 0;
            for (b = BUCKETS - 1; b >= 0; b--) {
                while (!is_empty(&queues[b])) {
                    list[i++] = dequeue(&queues[b]);
                }
            }
        }

        factor *= 10;

        if (step) {
            printf("step %d (%d의 자리): ", d + 1, factor / 10);
            print_array(list, n);
        }
    }

    free(queues);
}

// =========================================================
// 9. 라이브러리 qsort 함수
// =========================================================
int compare_inc(const void* arg1, const void* arg2) {
    if (*(int*)arg1 > *(int*)arg2) return 1;
    else if (*(int*)arg1 == *(int*)arg2) return 0;
    else return -1;
}

int compare_dec(const void* arg1, const void* arg2) {
    if (*(int*)arg1 < *(int*)arg2) return 1;
    else if (*(int*)arg1 == *(int*)arg2) return 0;
    else return -1;
}

void library_qsort(int list[], int n, char order) {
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
void copy_array(int dest[], int src[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

void compare_time(char order) {
    int* orig = (int*)malloc(sizeof(int) * TEST_SIZE);
    int* temp_arr = (int*)malloc(sizeof(int) * TEST_SIZE);
    clock_t start, end;

    if (orig == NULL || temp_arr == NULL) {
        printf("메모리 할당 실패!\n");
        return;
    }

    // 동일한 조건 비교를 위해 10만 개 난수 생성 (0 ~ 9999)
    srand((unsigned int)time(NULL));
    for (int i = 0; i < TEST_SIZE; i++) {
        orig[i] = rand() % 10000;
    }

    printf("\n[%d개 랜덤 데이터 정렬 실행 시간 비교 (%s)]\n",
        TEST_SIZE, (order == 'i') ? "오름차순" : "내림차순");
    printf("--------------------------------------------------\n");

    // 1. 선택 정렬
    copy_array(temp_arr, orig, TEST_SIZE);
    start = clock();
    selection_sort(temp_arr, TEST_SIZE, order, 0);
    end = clock();
    printf("선택 정렬 (Selection Sort) : %.4f 초\n", (double)(end - start) / CLOCKS_PER_SEC);

    // 2. 삽입 정렬
    copy_array(temp_arr, orig, TEST_SIZE);
    start = clock();
    insertion_sort(temp_arr, TEST_SIZE, order, 0);
    end = clock();
    printf("삽입 정렬 (Insertion Sort) : %.4f 초\n", (double)(end - start) / CLOCKS_PER_SEC);

    // 3. 버블 정렬
    copy_array(temp_arr, orig, TEST_SIZE);
    start = clock();
    bubble_sort(temp_arr, TEST_SIZE, order, 0);
    end = clock();
    printf("버블 정렬 (Bubble Sort)    : %.4f 초\n", (double)(end - start) / CLOCKS_PER_SEC);

    // 4. 쉘 정렬
    copy_array(temp_arr, orig, TEST_SIZE);
    start = clock();
    shell_sort(temp_arr, TEST_SIZE, order, 0);
    end = clock();
    printf("쉘 정렬   (Shell Sort)     : %.4f 초\n", (double)(end - start) / CLOCKS_PER_SEC);

    // 5. 합병 정렬
    copy_array(temp_arr, orig, TEST_SIZE);
    start = clock();
    merge_sort(temp_arr, 0, TEST_SIZE - 1, order, 0);
    end = clock();
    printf("합병 정렬 (Merge Sort)     : %.4f 초\n", (double)(end - start) / CLOCKS_PER_SEC);

    // 6. 히프 정렬
    copy_array(temp_arr, orig, TEST_SIZE);
    start = clock();
    heap_sort(temp_arr, TEST_SIZE, order, 0);
    end = clock();
    printf("히프 정렬 (Heap Sort)      : %.4f 초\n", (double)(end - start) / CLOCKS_PER_SEC);

    // 7. 퀵 정렬
    copy_array(temp_arr, orig, TEST_SIZE);
    start = clock();
    quick_sort(temp_arr, 0, TEST_SIZE - 1, order, 0);
    end = clock();
    printf("퀵 정렬   (Quick Sort)     : %.4f 초\n", (double)(end - start) / CLOCKS_PER_SEC);

    // 8. 기수 정렬
    copy_array(temp_arr, orig, TEST_SIZE);
    start = clock();
    radix_sort(temp_arr, TEST_SIZE, order, 0);
    end = clock();
    printf("기수 정렬 (Radix Sort)     : %.4f 초\n", (double)(end - start) / CLOCKS_PER_SEC);

    // 9. 라이브러리 qsort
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
// 표준 입력 함수 ('=' 나올 때까지 최대 50개 입력)
// ---------------------------------------------------------
int input_data(int arr[]) {
    int n = 0;
    char ch;

    printf("숫자 입력 (최대 %d개, 끝은 '='): ", MAX_SIZE);
    while (n < MAX_SIZE && scanf("%d", &arr[n]) == 1) {
        n++;
    }

    if (scanf(" %c", &ch) != 1 || ch != '=') {
        printf("입력 오류! 숫자만 입력하고 끝은 '='로 종료해야 합니다.\n");
        while (getchar() != '\n' && !feof(stdin));
        return -1;
    }

    return n;
}

// ---------------------------------------------------------
// 파일 입력 함수 (첫 줄: 개수 N, 이후 N줄: 데이터)
// ---------------------------------------------------------
int file_input(int arr[]) {
    char fname[100];
    int n = 0;

    printf("파일명을 입력하세요: ");
    scanf("%s", fname);

    FILE* fp = fopen(fname, "r");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return -1;
    }

    if (fscanf(fp, "%d", &n) != 1 || n <= 0 || n > MAX_SIZE) {
        printf("자료 개수 오류 (1 ~ %d개 가능)\n", MAX_SIZE);
        fclose(fp);
        return -1;
    }

    for (int i = 0; i < n; i++) {
        if (fscanf(fp, "%d", &arr[i]) != 1) {
            printf("데이터 읽기 오류\n");
            fclose(fp);
            return -1;
        }
    }

    fclose(fp);
    return n;
}

// ---------------------------------------------------------
// 메뉴 출력 함수
// ---------------------------------------------------------
void show_menu() {
    printf("\n2371214 이지형 11주차과제");
    printf("\n==========================\n");
    printf("   선택 정렬 : s\n");
    printf("   삽입 정렬 : i\n");
    printf("   버블 정렬 : b\n");
    printf("   합병 정렬 : m\n");
    printf("   히프 정렬 : h\n");
    printf("   기수 정렬 : r\n");
    printf("   퀵 정렬   : q\n");
    printf("   쉘 정렬   : l\n");
    printf("   qsort함수 : t\n");
    printf("   10만개비교: p\n");
    printf("프로그램 종료: x\n");
    printf("==========================\n");
    printf("원하는 정렬을 선택하시오 : ");
}

//----------------------메인함수---------------------------------

int main() {
    char menu, order;
    int mode, n = 0;
    int arr[MAX_SIZE];

    while (1) {
        show_menu();
        scanf(" %c", &menu);

        if (menu == 'x' || menu == 'X') {
            printf("프로그램을 종료합니다.\n");
            break;
        }

        if (menu != 's' && menu != 'i' && menu != 'b' && menu != 'm' &&
            menu != 'h' && menu != 'r' && menu != 'q' && menu != 'l' &&
            menu != 't' && menu != 'p') {
            printf("잘못된 메뉴 선택입니다.\n");
            continue;
        }

        printf("===================\n");
        printf("   오름차순 : i\n");
        printf("   내림차순 : d\n");
        printf("차순을 선택하시오 : ");
        scanf(" %c", &order);

        if (order != 'i' && order != 'd') {
            printf("잘못된 차순입니다.\n");
            continue;
        }

        if (menu == 'p') {
            compare_time(order);
            continue;
        }

        printf("입력 방식 선택 (1: 표준 입력, 2: 파일 입력) : ");
        scanf("%d", &mode);

        if (mode == 1) {
            n = input_data(arr);
        }
        else if (mode == 2) {
            n = file_input(arr);
        }
        else {
            printf("잘못된 입력 방식입니다.\n");
            continue;
        }

        if (n <= 0) {
            continue;
        }

        printf("\n[입력된 원본 자료]\n");
        print_array(arr, n);

        printf("\n[정렬 수행 과정]\n");
        switch (menu) {
        case 's': selection_sort(arr, n, order, 1); break;
        case 'i': insertion_sort(arr, n, order, 1); break;
        case 'b': bubble_sort(arr, n, order, 1);    break;
        case 'l': shell_sort(arr, n, order, 1);     break;
        case 'h': heap_sort(arr, n, order, 1);      break;
        case 'm': merge_sort(arr, 0, n - 1, order, 1); break;
        case 'q': quick_sort(arr, 0, n - 1, order, 1); break;
        case 'r': radix_sort(arr, n, order, 1);     break;
        case 't': library_qsort(arr, n, order);     break;
        }

        printf("\n[최종 정렬 결과]\n");
        print_array(arr, n);
        printf("정렬이 완료 되었습니다.\n");
    }

    return 0;
}