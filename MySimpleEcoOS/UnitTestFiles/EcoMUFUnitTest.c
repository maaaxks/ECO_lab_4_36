#include "EcoMUFUnitTest.h"

#define TEST_QUANTUM_US 20000U
#define TEST_TRACE_SIZE 24U

typedef struct EcoMUFTestCase {
    char_t* name;
    EcoMUFTask* tasks;
    uint16_t count;
    uint16_t critical;
    const char_t* trace;
    uint16_t ticks;
    uint16_t missTick;
    uint16_t missMask;
} EcoMUFTestCase;

typedef struct EcoMUFTestWork {
    uint64_t tick;
    uint16_t calls;
    char_t id;
} EcoMUFTestWork;

static EcoMUFTestWork g_xWork;

static void ECOCALLMETHOD TestWork(voidptr_t pContext, uint64_t tick) {
    g_xWork.id = *(char_t*)pContext;
    g_xWork.tick = tick;
    ++g_xWork.calls;
}

static char_t g_acTaskId[] = "ABC";

static EcoMUFTask g_axOverload[] = {
    {0, 8, 7, 9, TestWork, &g_acTaskId[0]},
    {2, 4, 1, 0, TestWork, &g_acTaskId[1]}
};
static EcoMUFTask g_axLaxity[] = {
    {0, 8, 1, 9, TestWork, &g_acTaskId[0]},
    {0, 10, 4, 0, TestWork, &g_acTaskId[1]}
};
static EcoMUFTask g_axFifo[] = {
    {1, 6, 1, 0, TestWork, &g_acTaskId[0]},
    {0, 7, 1, 0, TestWork, &g_acTaskId[1]},
    {0, 4, 2, 0, TestWork, &g_acTaskId[2]}
};
static EcoMUFTask g_axFullLoad[] = {
    {0, 2, 1, 0, TestWork, &g_acTaskId[0]},
    {0, 2, 1, 0, TestWork, &g_acTaskId[1]}
};
static const EcoMUFTestCase g_axCases[] = {
    {"1  CRITICALITY AND OVERLOAD", g_axOverload, 2, 2, "AABAAABAA", 9, 8, 1},
    {"2  LAXITY AND USER PRIORITY", g_axLaxity, 2, 3, "BABBB---", 8, 0, 0},
    {"3  FIFO AND IDLE", g_axFifo, 3, 7, "CCBACC-", 7, 0, 0},
    {"4  EXACTLY 100% CPU LOAD", g_axFullLoad, 2, 3, "ABABAB", 6, 0, 0}
};

static void WriteLine(IEcoVBIOS1Video* pVideo, uint16_t row, uint16_t color, char_t* text) {
    uint16_t length = 0;
    while (text[length] != 0) {
        ++length;
    }
    pVideo->pVTbl->WriteString(pVideo, 0, 0, 2, row, color, text, length);
}

static bool_t RunCase(IEcoTaskScheduler1MUF* pScheduler, IEcoSystemTimer1* pTimer,
    const EcoMUFTestCase* pCase, char_t* trace) {
    EcoMUFTick info;
    uint16_t critical = 0;
    uint16_t tick;
    uint16_t remaining[ECO_MUF_MAX_TASKS];
    uint16_t task;
    uint16_t released;
    uint16_t completed;
    uint64_t start;
    uint64_t target;
    bool_t passed = 1;

    trace[0] = 0;
    if (pScheduler->pVTbl->Configure(pScheduler, pCase->tasks, pCase->count, &critical) != 0 ||
        critical != pCase->critical) {
        return 0;
    }
    for (task = 0; task < pCase->count; ++task) {
        remaining[task] = 0;
    }
    start = pTimer->pVTbl->get_SingleTimerCounter(pTimer);
    for (tick = 0; tick < pCase->ticks; ++tick) {
        target = (uint64_t)tick * TEST_QUANTUM_US;
        while (pTimer->pVTbl->get_SingleTimerCounter(pTimer) - start < target) {
        }
        g_xWork.calls = 0;
        g_xWork.id = '-';
        if (pScheduler->pVTbl->Step(pScheduler, &info) != 0) {
            return 0;
        }
        trace[tick] = g_xWork.id;
        trace[tick + 1] = 0;
        released = 0;
        completed = 0;
        for (task = 0; task < pCase->count; ++task) {
            if (tick >= pCase->tasks[task].firstRelease &&
                (tick - pCase->tasks[task].firstRelease) % pCase->tasks[task].period == 0) {
                released |= (uint16_t)(1U << task);
                remaining[task] = pCase->tasks[task].budget;
            }
        }
        if (info.task == ECO_MUF_IDLE) {
            passed = passed && g_xWork.calls == 0;
        }
        else if (info.task < 0 || info.task >= pCase->count || remaining[info.task] == 0) {
            return 0;
        }
        else {
            if (--remaining[info.task] == 0) {
                completed = (uint16_t)(1U << info.task);
            }
            passed = passed && g_xWork.calls == 1 && g_xWork.tick == tick &&
                g_xWork.id == g_acTaskId[info.task];
        }
        passed = passed && info.tick == tick && trace[tick] == pCase->trace[tick] &&
            info.released == released && info.completed == completed &&
            info.missed == (tick == pCase->missTick ? pCase->missMask : 0);
    }
    return passed;
}

int16_t EcoMUFUnitTest(IEcoTaskScheduler1MUF* pScheduler, IEcoSystemTimer1* pTimer, IEcoVBIOS1Video* pVideo) {
    char_t trace[TEST_TRACE_SIZE];
    uint16_t i;
    uint16_t row;
    bool_t passed;
    bool_t allPassed = 1;

    WriteLine(pVideo, 1, CHARACTER_ATTRIBUTE_FORE_COLOR_YELLOW, "ECO OS  LAB 4  TASK 36  MAXIMUM URGENCY FIRST");
    WriteLine(pVideo, 2, CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, "RASPBERRY PI 3   QUANTUM 20 MS   (-) IDLE");
    for (i = 0; i < sizeof(g_axCases) / sizeof(g_axCases[0]); ++i) {
        row = (uint16_t)(4 + 3 * i);
        WriteLine(pVideo, row, CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, g_axCases[i].name);
        passed = RunCase(pScheduler, pTimer, &g_axCases[i], trace);
        WriteLine(pVideo, (uint16_t)(row + 1), CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, trace);
        WriteLine(pVideo, (uint16_t)(row + 2), passed ? CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN :
            CHARACTER_ATTRIBUTE_FORE_COLOR_RED, passed ? "PASS" : "FAIL");
        allPassed = allPassed && passed;
    }
    WriteLine(pVideo, 17, allPassed ? CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN : CHARACTER_ATTRIBUTE_FORE_COLOR_RED,
        allPassed ? "RESULT  4/4 PASSED" : "RESULT  FAILED");
    return allPassed ? 0 : -1;
}
