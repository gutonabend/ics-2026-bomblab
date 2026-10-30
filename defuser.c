#include "defuser.h"

#include <inttypes.h>
#include <stdio.h>

#define MAX_FIELDS 8

/*
 * 把 values 中的 count 个整数写成一行“空格分隔的无符号十进制整数”，存入 out。
 * 成功返回 0；count 为 0（还没有实现）、snprintf 出错或结果被截断时返回非零。
 */
static int write_answer(char *out, size_t cap, const uint32_t *values, size_t count) {
    size_t used = 0;
    for (size_t i = 0; i < count; ++i) {
        int size = snprintf(out + used, cap - used, "%s%" PRIu32, i ? " " : "", values[i]);
        if (size < 0 || (size_t)size >= cap - used) return 1;
        used += (size_t)size;
    }
    return count == 0;
}

int solve_phase_1(uint64_t challenge, char *out, size_t cap) {
    uint32_t values[MAX_FIELDS] = {0};
    size_t count = 0;
    (void)challenge;
    // TODO: 根据 phase_01 的汇编，用 challenge 算出口令中的各个整数，依次存入 values，并把 count 改为整数个数。
    uint32_t H = (uint32_t)(challenge >> 32);
    uint32_t L = (uint32_t)challenge;
    uint32_t M = (uint32_t)(challenge >> 16);
    uint32_t s0 = (5u * L) ^ (H + 0x14c9u);
    uint32_t s1 = 0xe3beu + 3u * (H - M);
    values[0] = (5u * s0 + s1) ^ 0xfdfeu;
    count     = 1;
    return write_answer(out, cap, values, count);
}

int solve_phase_2(uint64_t challenge, char *out, size_t cap) {
    uint32_t values[MAX_FIELDS] = {0};
    size_t count = 0;
    (void)challenge;
    // TODO: 根据 phase_02 的汇编，用 challenge 算出口令中的各个整数，依次存入 values，并把 count 改为整数个数。
    values[0] = (uint32_t)((challenge >> 18) & 0x7f);
    for (int k = 0; k < 5; k++) {
        uint32_t bits = (uint32_t)((challenge >> (9 + 5 * k)) & 0xf);
        values[k + 1] = (values[k] + bits) ^ (uint32_t)(4 * (k + 1));
    }
    count = 6;
    return write_answer(out, cap, values, count);
}

static uint32_t p3_case0(uint32_t x) { return (x ^ 0x4341u) + (x >> 1); }
static uint32_t p3_case1(uint32_t x) { return 0x8d72u + 5u * x; }
static uint32_t p3_case2(uint32_t x) { return (4u * x) ^ 0x3bacu; }
static uint32_t p3_case3(uint32_t x) { return 0x9a5du + 3u * x; }
static uint32_t p3_case4(uint32_t x) { return 0xb1bbu + 3u * x; }
static uint32_t p3_case5(uint32_t x) { return 0xdea3u + 5u * x; }
static uint32_t p3_case6(uint32_t x) { return (4u * x) ^ 0xed54u; }
static uint32_t p3_case7(uint32_t x) { return (x ^ 0x5470u) + (x >> 2); }

static uint32_t p3_dispatch(uint32_t sel, uint32_t x) {
    switch (sel) {
    case 0: return p3_case2(x);
    case 1: return p3_case1(x);
    case 2: return p3_case5(x);
    case 3: return p3_case0(x);
    case 4: return p3_case6(x);
    case 5: return p3_case7(x);
    case 6: return p3_case4(x);
    case 7: return p3_case3(x);
    default: return 0;
    }
}
int solve_phase_3(uint64_t challenge, char *out, size_t cap) {
    uint32_t values[MAX_FIELDS] = {0};
    size_t count = 0;
    (void)challenge;
    // TODO: 根据 phase_03 的汇编，用 challenge 算出口令中的各个整数，依次存入 values，并把 count 改为整数个数。
    uint32_t sel = (uint32_t)(challenge & 7);
    uint32_t x   = (uint32_t)(challenge >> 32) ^ (uint32_t)(challenge >> 3);
    values[0] = sel;
    values[1] = p3_dispatch(sel, x);
    count     = 2;
    return write_answer(out, cap, values, count);
}

static uint32_t p4_walk(uint32_t target, uint32_t low, uint32_t high, uint32_t key) {
    uint32_t mid = low + ((high - low) >> 1);
    if (mid == target)
        return (mid + 0x6cu) ^ key;
    uint32_t term = mid + key;
    if (target < mid) {
        uint32_t r = p4_walk(target, low, mid - 1, key);
        return (5u * r) ^ term ^ 0x15u;
    } else {
        uint32_t r = p4_walk(target, mid + 1, high, key);
        return (5u * r) ^ term ^ 0x12u;
    }
}
int solve_phase_4(uint64_t challenge, char *out, size_t cap) {
    uint32_t values[MAX_FIELDS] = {0};
    size_t count = 0;
    (void)challenge;
    // TODO: 根据 phase_04 的汇编，用 challenge 算出口令中的各个整数，依次存入 values，并把 count 改为整数个数。
    uint32_t target = (uint32_t)(challenge & 0x7f);
    uint32_t key    = (uint32_t)(challenge >> 7) ^ (uint32_t)(challenge >> 32);
    values[0] = p4_walk(target, 0, 0x7f, key);
    count     = 1;
    return write_answer(out, cap, values, count);
}

struct p5_node { uint32_t f0, f4; int next; };
static const struct p5_node p5_nodes[] = {
{ 0x000005cbu, 0x00000156u, -1 }, { 0x00002bb7u, 0x0000024au,  4 }, { 0x0000bb18u, 0x00000065u,  0 },
{ 0x000086a6u, 0x00000713u,  6 }, { 0x00001ec0u, 0x0000090du,  7 },{ 0x0000fe20u, 0x00000a55u,  1 },
{ 0x0000ddedu, 0x00000666u,  9 },{ 0x0000c797u, 0x00000563u,  2 },{ 0x0000888fu, 0x00000441u, 11 },
{ 0x00004d1fu, 0x00000b70u, 10 },{ 0x00004aa1u, 0x00000822u,  5 },{ 0x00009d01u, 0x00000320u,  3 },
};

static const int p5_heads[8] = { 8, 11, 3, 6, 9, 10, 5, 1 };
static uint32_t p5_traverse(uint64_t challenge, uint32_t *out) {
    int p = p5_heads[(uint32_t)(challenge & 7)];

    uint32_t x = (uint32_t)(challenge >> 6)
               ^ (uint32_t)(challenge >> 32)
               ^ 0xaa8fu;
    x += p5_nodes[p].f0;
    x = 5u * x;
    *out = p5_nodes[p].f4;
    x ^= p5_nodes[p].f4;

    uint32_t n = (uint32_t)((challenge >> 3) & 3);
    for (uint32_t i = 1; i <= n; i++) {
        p = p5_nodes[p].next;
        x += p5_nodes[p].f0;
        x = 5u * x;
        *out = p5_nodes[p].f4;
        x ^= p5_nodes[p].f4;
    }
    return x;
}
int solve_phase_5(uint64_t challenge, char *out, size_t cap) {
    uint32_t values[MAX_FIELDS] = {0};
    size_t count = 0;
    (void)challenge;
    // TODO: 根据 phase_05 的汇编，用 challenge 算出口令中的各个整数，依次存入 values，并把 count 改为整数个数。
    uint32_t tmp = 0;
    uint32_t v0 = p5_traverse(challenge, &tmp);
    values[0] = v0;
    values[1] = tmp;
    count     = 2;
    return write_answer(out, cap, values, count);
}

static uint32_t p6_op_0(uint32_t x) { return (0x2764u + 4u * x) ^ (3u * x); }
static uint32_t p6_op_1(uint32_t x) { return (x >> 3) | (x << 29); }
static uint32_t p6_op_2(uint32_t x) { return (x ^ 0x223eu) + (x << 5); }
static uint32_t p6_op_3(uint32_t x) { return ((x << 2) | (x >> 30)) ^ 0x43b1u; }
static uint32_t p6_op_4(uint32_t x) { return (x + 0x10c1u) ^ (x >> 5); }
static uint32_t p6_op_5(uint32_t x) { return ((x >> 3) ^ x) + 0xe622u; }

typedef uint32_t (*p6_fn)(uint32_t);

static const p6_fn p6_table[8] = {
    p6_op_5, p6_op_0, p6_op_3, p6_op_1, p6_op_4, p6_op_2, p6_op_5, p6_op_3
};
int solve_phase_6(uint64_t challenge, char *out, size_t cap) {
    uint32_t values[MAX_FIELDS] = {0};
    size_t count = 0;
    (void)challenge;
    // TODO: 根据 phase_06 的汇编，用 challenge 算出口令中的各个整数，依次存入 values，并把 count 改为整数个数。
    uint32_t x0   = (uint32_t)(challenge >> 6) ^ (uint32_t)(challenge >> 32);
    uint32_t idx1 = (uint32_t)(challenge & 7);
    uint32_t idx2 = (uint32_t)((challenge & 0x38) >> 3);
    uint32_t t1 = p6_table[idx1](x0);
    uint32_t t2 = p6_table[idx2](t1 ^ 0x837cu);
    values[0] = t2 + 0x373du;    
    count     = 1;
    return write_answer(out, cap, values, count);
}


static uint32_t secret_mix(uint32_t x)
{
    uint32_t v = (x << 7) | (x >> 25);  
    v += 0x50d7u;
    v ^= 0xa3bdu;
    return v;
}

int solve_secret(uint64_t challenge, uint64_t context, char *out, size_t cap) {
    (void)challenge;
    (void)context;
    (void)out;
    (void)cap;
    // TODO（选做）: 根据 secret_gate、secret_copy 和 secret_phase 的汇编构造完整的第七行，写入 out 后返回 0。
    // 第七行不一定只有整数，可以直接用 snprintf 写入；还没完成时保持返回 1，测试会显示 not attempted。
    uint64_t P = challenge;   
    uint64_t Q = context;    
    uint32_t A = (uint32_t)(Q & 3u);         
    uint32_t P_lo = (uint32_t)P;
    uint32_t P_hi = (uint32_t)(P >> 32);
    uint32_t Q_lo = (uint32_t)Q;
    uint32_t Q_hi = (uint32_t)(Q >> 32);
    uint32_t r8d = Q_hi ^ Q_lo;              
    uint32_t t   = P_hi ^ P_lo;               
    uint32_t X   = t ^ r8d;                  
    uint32_t r9d = (A * 0x50d7u) ^ ((uint32_t)(Q >> 16));
    uint32_t B = secret_mix(X) ^ r9d;         
    uint32_t C = B ^ (r8d + A + 0xa3bdu + (t >> 7)); 
     static const char prefix[] =
        "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";  

    int n = snprintf(out, cap,
                     "%sOPEN%" PRIu32 " %" PRIu32 " %" PRIu32,
                     prefix, A, B, C);
    if (n < 0 || (size_t)n >= cap)
        return 1;                      
    return 0;
}