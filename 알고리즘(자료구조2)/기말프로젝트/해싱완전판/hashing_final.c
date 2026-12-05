#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TABLE 100
#define MAX_KEYS 100
#define EMPTY_SLOT -1

// =========================================================
// 문자열 키 -> 정수 키 변환 (천인국 교재 기준)
// =========================================================
int str_to_key_ascii_sum(const char* s) {
    int sum = 0;
    while (*s) {
        sum += (unsigned char)(*s);
        s++;
    }
    return sum;
}

int str_to_key_horner(const char* s) {
    int hash_val = 0;
    while (*s) {
        hash_val = 31 * hash_val + (unsigned char)(*s);
        s++;
    }
    return (hash_val < 0) ? -hash_val : hash_val;
}

// =========================================================
// 입력 유틸리티
// =========================================================
int input_int_keys(int keys[]) {
    int n = 0;
    char ch;
    printf("정수 키 입력 (공백 구분, 끝은 '=' 입력): ");
    while (n < MAX_KEYS && scanf("%d", &keys[n]) == 1) {
        n++;
    }
    if (scanf(" %c", &ch) != 1 || ch != '=') {
        printf("입력 오류! 숫자 입력 후 마지막에 '='를 입력하세요.\n");
        while (getchar() != '\n' && !feof(stdin));
        return -1;
    }
    return n;
}

int input_str_keys(int keys[], char raw_strs[][50], int str_mode) {
    int n = 0;
    char buf[50];
    printf("문자열 키 입력 (공백 구분, 끝은 '=' 입력): ");
    while (n < MAX_KEYS && scanf("%s", buf) == 1) {
        if (strcmp(buf, "=") == 0) break;
        strcpy(raw_strs[n], buf);
        if (str_mode == 1) keys[n] = str_to_key_ascii_sum(buf);
        else               keys[n] = str_to_key_horner(buf);
        printf("   -> \"%s\" => 정수 변환 키 k = %d\n", raw_strs[n], keys[n]);
        n++;
    }
    return n;
}

// =========================================================
// 테이블 출력 및 적재율 / 최대 클러스터 분석
// =========================================================
void print_open_table(int ht[], int m) {
    printf("   [테이블] ");
    for (int i = 0; i < m; i++) {
        if (ht[i] == EMPTY_SLOT) printf("[%d: - ] ", i);
        else printf("[%d:%3d] ", i, ht[i]);
    }
    printf("\n");
}

void analyze_open_table(int ht[], int m, int inserted_cnt, int total_probes) {
    int max_cluster = 0, cur_cluster = 0;
    for (int i = 0; i < m; i++) {
        if (ht[i] != EMPTY_SLOT) {
            cur_cluster++;
            if (cur_cluster > max_cluster) max_cluster = cur_cluster;
        }
        else {
            cur_cluster = 0;
        }
    }
    printf("--------------------------------------------------\n");
    printf("[해싱 통계 분석]\n");
    printf(" - 저장된 키 개수: %d / %d (적재율 alpha = %.3f)\n",
        inserted_cnt, m, (float)inserted_cnt / m);
    printf(" - 총 조사(비교) 횟수: %d회 | 평균 조사 횟수: %.2f회\n",
        total_probes, (inserted_cnt > 0) ? (float)total_probes / inserted_cnt : 0.0f);
    printf(" - 최대 연속 클러스터 길이: %d칸\n", max_cluster);
    printf("--------------------------------------------------\n");
}

// =========================================================
// 개방 주소법 (1: 선형조사, 2: 이차조사, 3: 이중해싱)
// =========================================================
int get_step_pos(int h1, int h2, int i, int m, int method) {
    if (method == 1) return (h1 + i) % m;          // 선형 조사법
    if (method == 2) return (h1 + i * i) % m;      // 이차 조사법
    return (h1 + i * h2) % m;                      // 이중 해싱법
}

void run_open_addressing(int keys[], int n, int m, int method, int h2_type, int c_val) {
    int ht[MAX_TABLE];
    int total_probes = 0, inserted_cnt = 0;
    for (int i = 0; i < m; i++) ht[i] = EMPTY_SLOT;

    printf("\n[개방 주소법 삽입 추적] M = %d\n", m);
    printf("--------------------------------------------------\n");

    for (int idx = 0; idx < n; idx++) {
        int k = keys[idx];
        int h1 = k % m;
        int h2 = 1;
        if (method == 3) {
            if (h2_type == 1) h2 = c_val - (k % c_val);
            else              h2 = 1 + (k % c_val);
        }

        printf("키 %d 삽입 (h1 = %d %% %d = %d", k, k, m, h1);
        if (method == 3) printf(", h2 = %d", h2);
        printf("):\n");

        int i = 0, pos, success = 0;
        while (i < m) {
            pos = get_step_pos(h1, h2, i, m, method);
            total_probes++;

            if (ht[pos] == EMPTY_SLOT) {
                ht[pos] = k;
                inserted_cnt++;
                printf("   -> i=%d: 버킷[%d] 비어있음 -> 저장! (조사 %d회)\n", i, pos, i + 1);
                success = 1;
                break;
            }
            else {
                printf("   -> i=%d: 버킷[%d] 충돌! (기존값: %d)\n", i, pos, ht[pos]);
                i++;
            }
        }
        if (!success) {
            printf("   => [삽입 실패] 빈 슬롯을 찾지 못했습니다!\n");
        }
        print_open_table(ht, m);
    }

    analyze_open_table(ht, m, inserted_cnt, total_probes);

    // 추가 탐색 추적 기능
    char ans;
    printf("생성된 테이블에서 특정 키 탐색(Search)을 추적할까요? (y/n): ");
    scanf(" %c", &ans);
    while (ans == 'y' || ans == 'Y') {
        int target, h1, h2 = 1, i = 0, pos, probes = 0, found = 0;
        printf("탐색할 키 입력: ");
        scanf("%d", &target);
        h1 = target % m;
        if (method == 3) {
            h2 = (h2_type == 1) ? (c_val - (target % c_val)) : (1 + (target % c_val));
        }

        while (i < m) {
            pos = get_step_pos(h1, h2, i, m, method);
            probes++;
            if (ht[pos] == target) {
                printf("   => [탐색 성공] i=%d, 버킷[%d]에서 발견! (비교 %d회)\n", i, pos, probes);
                found = 1;
                break;
            }
            else if (ht[pos] == EMPTY_SLOT) {
                printf("   => [탐색 실패] i=%d, 버킷[%d]가 비어있어 탐색 중단 (비교 %d회)\n", i, pos, probes);
                found = 1;
                break;
            }
            else {
                printf("   -> i=%d: 버킷[%d](%d) 불일치 -> 다음 조사\n", i, pos, ht[pos]);
                i++;
            }
        }
        if (!found) printf("   => [탐색 실패] 테이블 전체 조사 완료 (비교 %d회)\n", probes);

        printf("다른 키도 탐색할까요? (y/n): ");
        scanf(" %c", &ans);
    }
}

// =========================================================
// 체이닝 (Chaining)
// =========================================================
typedef struct ChainNode {
    int key;
    struct ChainNode* link;
} ChainNode;

void run_chaining(int keys[], int n, int m, int insert_pos) {
    ChainNode* ht[MAX_TABLE] = { NULL };
    printf("\n[체이닝(Chaining) 해싱 추적] M = %d (%s)\n",
        m, (insert_pos == 1) ? "맨 앞 삽입[교재기본]" : "맨 뒤 삽입");
    printf("--------------------------------------------------\n");

    for (int idx = 0; idx < n; idx++) {
        int k = keys[idx];
        int pos = k % m;
        ChainNode* node = (ChainNode*)malloc(sizeof(ChainNode));
        node->key = k;
        node->link = NULL;

        if (insert_pos == 1 || ht[pos] == NULL) {
            node->link = ht[pos];
            ht[pos] = node;
        }
        else {
            ChainNode* cur = ht[pos];
            while (cur->link != NULL) cur = cur->link;
            cur->link = node;
        }
        printf("키 %d -> 버킷[%d] 연결\n", k, pos);
    }

    printf("\n[최종 체이닝 테이블]\n");
    int total_search_probes = 0;
    for (int i = 0; i < m; i++) {
        printf("버킷[%2d] -> ", i);
        ChainNode* p = ht[i];
        int depth = 1;
        while (p != NULL) {
            printf("[%d] -> ", p->key);
            total_search_probes += depth;
            depth++;
            p = p->link;
        }
        printf("NULL\n");
    }
    printf("--------------------------------------------------\n");
    printf("적재율 alpha = %.3f | 성공 탐색 평균 비교 횟수: %.2f회\n",
        (float)n / m, (n > 0) ? (float)total_search_probes / n : 0.0f);
}

// =========================================================
// 메인 함수
// =========================================================
int main() {
    int menu, key_type, str_mode, m, n, c_val = 0, h2_type = 1, chain_mode = 1;
    int keys[MAX_KEYS];
    char raw_strs[MAX_KEYS][50];

    while (1) {
        printf("\n=== [2371214 이지형 기말고사 검산기: 해싱 완전판] ===\n");
        printf("   1. 선형 조사법 (Linear Probing)\n");
        printf("   2. 이차 조사법 (Quadratic Probing)\n");
        printf("   3. 이중 해싱법 (Double Hashing)\n");
        printf("   4. 체이닝 (Chaining)\n");
        printf("   0. 프로그램 종료\n");
        printf("====================================================\n");
        printf("해싱 방법을 선택하시오 : ");
        scanf("%d", &menu);

        if (menu == 0) {
            printf("프로그램을 종료합니다.\n");
            break;
        }
        if (menu < 1 || menu > 4) {
            printf("잘못된 선택입니다.\n");
            continue;
        }

        printf("해시 테이블 크기(M) 입력: ");
        scanf("%d", &m);
        if (m <= 0 || m > MAX_TABLE) {
            printf("테이블 크기 오류 (1 ~ %d)\n", MAX_TABLE);
            continue;
        }

        if (menu == 3) {
            printf("이중 해싱 보조 함수 선택 (1: C - (k %% C) [교재기본], 2: 1 + (k %% C)): ");
            scanf("%d", &h2_type);
            printf("상수 C 입력 (M보다 작은 소수): ");
            scanf("%d", &c_val);
        }

        if (menu == 4) {
            printf("체이닝 연결 방식 (1: 맨 앞 삽입[교재기본], 2: 맨 뒤 삽입): ");
            scanf("%d", &chain_mode);
        }

        printf("입력 키 타입 (1: 정수 키, 2: 문자열 키): ");
        scanf("%d", &key_type);

        if (key_type == 1) {
            n = input_int_keys(keys);
        }
        else {
            printf("문자열 변환 방식 (1: 아스키코드 단순합, 2: 호너의 방법[31 곱셈]): ");
            scanf("%d", &str_mode);
            n = input_str_keys(keys, raw_strs, str_mode);
        }

        if (n <= 0) continue;

        if (menu >= 1 && menu <= 3) {
            run_open_addressing(keys, n, m, menu, h2_type, c_val);
        }
        else if (menu == 4) {
            run_chaining(keys, n, m, chain_mode);
        }
    }
    return 0;
}