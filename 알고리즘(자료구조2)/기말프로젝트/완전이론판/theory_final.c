#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// 1. 정렬 알고리즘 총정리표
void print_sorting_summary() {
    printf("\n==================== [1. 정렬 알고리즘 총정리표] ====================\n");
    printf("%-10s | %-10s | %-10s | %-10s | %-8s | %-6s | %-8s\n",
        "정렬명", "최선(Best)", "평균(Avg)", "최악(Worst)", "공간", "안정성", "제자리");
    printf("---------------------------------------------------------------------\n");
    printf("%-10s | %-10s | %-10s | %-10s | %-8s | %-6s | %-8s\n", "선택정렬", "O(N^2)", "O(N^2)", "O(N^2)", "O(1)", "X", "O");
    printf("%-10s | %-10s | %-10s | %-10s | %-8s | %-6s | %-8s\n", "삽입정렬", "O(N)", "O(N^2)", "O(N^2)", "O(1)", "O", "O");
    printf("%-10s | %-10s | %-10s | %-10s | %-8s | %-6s | %-8s\n", "버블정렬", "O(N^2)", "O(N^2)", "O(N^2)", "O(1)", "O", "O");
    printf("%-10s | %-10s | %-10s | %-10s | %-8s | %-6s | %-8s\n", "셸정렬", "O(N)", "O(N^1.5)", "O(N^2)", "O(1)", "X", "O");
    printf("%-10s | %-10s | %-10s | %-10s | %-8s | %-6s | %-8s\n", "합병정렬", "O(NlogN)", "O(NlogN)", "O(NlogN)", "O(N)", "O", "X");
    printf("%-10s | %-10s | %-10s | %-10s | %-8s | %-6s | %-8s\n", "퀵정렬", "O(NlogN)", "O(NlogN)", "O(N^2)", "O(logN)", "X", "O");
    printf("%-10s | %-10s | %-10s | %-10s | %-8s | %-6s | %-8s\n", "힙정렬", "O(NlogN)", "O(NlogN)", "O(NlogN)", "O(1)", "X", "O");
    printf("%-10s | %-10s | %-10s | %-10s | %-8s | %-6s | %-8s\n", "기수정렬", "O(dN)", "O(dN)", "O(dN)", "O(N+k)", "O", "X");
    printf("=====================================================================\n");
    printf("* 퀵정렬 최악 O(N^2) 조건: 이미 정렬된 배열에서 맨 앞/뒤 원소를 피벗으로 잡을 때\n");
    printf("* 버블정렬 개선(교환 없으면 종료) 시 최선 O(N)\n");
}

// 2. 이진 탐색 & 트리 비교 횟수/높이 계산기
void calc_search_metrics() {
    long long n;
    printf("\n데이터 개수 N을 입력하시오 (예: 100000000) : ");
    if (scanf("%lld", &n) != 1 || n <= 0) {
        printf("잘못된 입력입니다.\n");
        return;
    }

    double log2_val = log((double)n) / log(2.0);
    int worst_cmp = (int)floor(log2_val) + 1;
    int avg_cmp = (int)floor(log2_val);
    int min_tree_h = (int)floor(log2_val) + 1;

    printf("\n==================== [2. N = %lld 계산 결과] ====================\n", n);
    printf("1) log2(%lld) 정확한 실수값       : %.6f\n", n, log2_val);
    printf("2) 이진 탐색 최악 비교 횟수      : %d 회  (공식: floor(log2 N) + 1)\n", worst_cmp);
    printf("3) 이진 탐색 평균 비교 횟수      : 약 %d 회 (공식: ~log2 N)\n", avg_cmp);
    printf("4) 순차 탐색 평균 / 최악 비교    : %.1f 회 / %lld 회\n", (n + 1) / 2.0, n);
    printf("5) 완전 이진 트리 높이 (최소)    : %d\n", min_tree_h);
    printf("6) 경사 이진 탐색 트리 높이(최악): %lld\n", n);
    printf("=====================================================================\n");
}

// 3. 해싱 적재율 & 충돌 분석기
void calc_hashing_metrics() {
    int m, n;
    printf("\n해시 테이블 크기 M (버킷 수) 입력 : ");
    scanf("%d", &m);
    printf("저장된 데이터 개수 N 입력        : ");
    scanf("%d", &n);

    if (m <= 0 || n < 0) {
        printf("잘못된 입력입니다.\n");
        return;
    }

    double alpha = (double)n / m;
    printf("\n==================== [3. 해싱 분석 결과] ====================\n");
    printf("1) 적재율 (alpha = N / M) : %.4f (%d / %d)\n", alpha, n, m);
    if (alpha > 1.0) {
        printf("2) 개방 주소법 가능 여부  : [불가능] (N > M 이므로 체이닝만 가능)\n");
    }
    else if (alpha >= 0.7) {
        printf("2) 개방 주소법 상태 경고  : [위험] 적재율 0.7 이상 -> 군집화 급증, 재해싱(Rehashing) 권장!\n");
    }
    else {
        printf("2) 개방 주소법 상태       : [양호] 평균 탐색 O(1) 유지 가능\n");
    }
    printf("3) 체이닝 평균 탐색 길이  : 성공 약 %.2f회 / 실패 %.2f회\n", 1.0 + alpha / 2.0, alpha);
    printf("4) 제산법 M 권장 조건     : 2^p 를 피한 소수(Prime Number) 사용\n");
    printf("=============================================================\n");
}

// 4. 탐색 구조 총정리표
void print_search_summary() {
    printf("\n==================== [4. 탐색 자료구조 총정리표] ====================\n");
    printf("%-14s | %-10s | %-10s | %-28s\n", "탐색 구조", "평균 시간", "최악 시간", "핵심 특징 및 주의사항");
    printf("---------------------------------------------------------------------\n");
    printf("%-14s | %-10s | %-10s | %-28s\n", "순차 탐색", "O(N)", "O(N)", "정렬 불필요, 구현 가장 간단");
    printf("%-14s | %-10s | %-10s | %-28s\n", "이진 탐색", "O(logN)", "O(logN)", "정렬 필수, 삽입/삭제 시 O(N)");
    printf("%-14s | %-10s | %-10s | %-28s\n", "보간 탐색", "O(loglogN)", "O(N)", "균등 분포 데이터에 최적");
    printf("%-14s | %-10s | %-10s | %-28s\n", "이진탐색트리", "O(logN)", "O(N)", "정렬된 데이터 삽입 시 경사트리");
    printf("%-14s | %-10s | %-10s | %-28s\n", "AVL 트리", "O(logN)", "O(logN)", "|BF|<=1 유지 (LL, RR, LR, RL)");
    printf("%-14s | %-10s | %-10s | %-28s\n", "2-3 트리", "O(logN)", "O(logN)", "상향식 분할(Bottom-up), 리프동일");
    printf("%-14s | %-10s | %-10s | %-28s\n", "2-3-4 트리", "O(logN)", "O(logN)", "하향식 분할(Top-down), 4노드분할");
    printf("%-14s | %-10s | %-10s | %-28s\n", "해싱(Hashing)", "O(1)", "O(N)", "순서 정렬 탐색(범위탐색) 불가");
    printf("=====================================================================\n");
}

// 5. 기말고사 단골 함정 & 서술형 핵심 노트
void print_exam_notes() {
    printf("\n==================== [5. 기말고사 서술형/함정 핵심 노트] ====================\n");
    printf("[1] 오름차순/내림차순 데이터를 일반 BST에 넣으면?\n");
    printf("    -> 한쪽으로만 치우친 경사 트리(높이 N)가 되어 탐색 시간이 O(N)으로 저하됨.\n");
    printf("    -> 해결책: AVL 트리(회전) 또는 2-3 / 2-3-4 트리(노드 분할) 사용.\n\n");
    printf("[2] 2-3-4 트리에서 내려가면서(Top-down) 4-노드를 미리 분할하는 이유?\n");
    printf("    -> 리프에서 오버플로우 발생 시 부모로 거슬러 올라가는 연쇄 분할을 방지하고,\n");
    printf("       부모 노드에 항상 빈 공간이 있음을 보장하기 위해.\n\n");
    printf("[3] 개방 주소법에서 삭제 시 그냥 빈칸(EMPTY)으로 두면 안 되는 이유?\n");
    printf("    -> 충돌로 인해 뒤쪽 인덱스에 저장된 동거자(Synonym)의 탐색 경로가 끊어짐.\n");
    printf("    -> 해결책: EMPTY(미사용), OCCUPIED(사용중), DELETED(삭제됨) 3상태로 구분.\n\n");
    printf("[4] 군집화(Clustering) 비교\n");
    printf("    -> 선형 조사법: 1차 군집화 발생 (인접 슬롯이 덩어리로 뭉침)\n");
    printf("    -> 이차 조사법: 1차 군집화 해결, 초기 해시값이 같으면 경로가 겹치는 2차 군집화 발생\n");
    printf("    -> 이중 해싱법: 키마다 보폭 h2(k)가 달라 1차, 2차 군집화 모두 해결\n");
    printf("=============================================================================\n");
}

// 6. 해싱 인덱스 & 충돌 조사 경로 계산기 (선형 / 이차 / 이중해싱)
void calc_hashing_probe() {
    int m, r, key;
    printf("\n해시 테이블 크기 M 입력 (예: 11)             : ");
    scanf("%d", &m);
    printf("이중해싱용 소수 R 입력 h2(k) = R - (k %% R) (예: 7) : ");
    scanf("%d", &r);

    if (m <= 0 || r <= 0) {
        printf("잘못된 입력입니다.\n");
        return;
    }

    while (1) {
        printf("\n계산할 키(Key) 입력 (이전 메뉴로 돌아가려면 -1) : ");
        scanf("%d", &key);
        if (key == -1) break;

        int h1 = key % m;
        int h2 = r - (key % r);

        printf("\n--- [Key = %d 계산 결과 (M = %d, R = %d)] ---\n", key, m, r);
        printf("기본 해시값 h1(%d) = %d %% %d = %d\n", key, key, m, h1);
        printf("이중해싱 보폭 h2(%d) = %d - (%d %% %d) = %d\n\n", key, r, key, r, h2);

        printf("시도(i)   : ");
        for (int i = 0; i < 7; i++) printf(" i=%-3d", i);
        printf("\n선형조사  : ");
        for (int i = 0; i < 7; i++) printf(" %-5d", (h1 + i) % m);
        printf("\n이차조사  : ");
        for (int i = 0; i < 7; i++) printf(" %-5d", (h1 + i * i) % m);
        printf("\n이중해싱  : ");
        for (int i = 0; i < 7; i++) printf(" %-5d", (h1 + i * h2) % m);
        printf("\n----------------------------------------------\n");
    }
}

int main() {
    int menu;
    while (1) {
        printf("\n=== [2371214 이지형 기말고사 - 이론/계산/비교 완전판] ===\n");
        printf("  1. 정렬 알고리즘 8종 복잡도·안정성 총정리표\n");
        printf("  2. 이진 탐색 / 트리 비교 횟수 & 높이 계산기\n");
        printf("  3. 해싱 적재율(alpha) & 충돌/재해싱 분석기\n");
        printf("  4. 탐색 자료구조 8종 복잡도·특징 총정리표\n");
        printf("  5. 기말고사 서술형 & 단골 함정 핵심 노트\n");
        printf("  6. 해싱 인덱스 & 충돌 조사 경로 계산기 (선형/이차/이중해싱)\n");
        printf("  0. 프로그램 종료\n");
        printf("==========================================================\n");
        printf("메뉴를 선택하시오 : ");
        if (scanf("%d", &menu) != 1) break;

        switch (menu) {
        case 1: print_sorting_summary(); break;
        case 2: calc_search_metrics(); break;
        case 3: calc_hashing_metrics(); break;
        case 4: print_search_summary(); break;
        case 5: print_exam_notes(); break;
        case 6: calc_hashing_probe(); break;
        case 0: printf("프로그램을 종료합니다. 시험 파이팅!\n"); return 0;
        default: printf("잘못된 선택입니다.\n");
        }
    }
    return 0;
}