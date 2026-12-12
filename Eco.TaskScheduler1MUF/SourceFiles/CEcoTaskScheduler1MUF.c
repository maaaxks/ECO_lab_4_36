#include "CEcoTaskScheduler1MUF.h"

typedef struct CEcoMUFTask {
    EcoMUFTask config;
    uint64_t release;
    uint64_t deadline;
    uint16_t remaining;
} CEcoMUFTask;

typedef struct CEcoTaskScheduler1MUF {
    IEcoTaskScheduler1MUF m_IInterface;
    uint32_t m_cRef;
    uint16_t m_Count;
    uint16_t m_Critical;
    bool_t m_InStep;
    uint64_t m_Tick;
    CEcoMUFTask m_Tasks[ECO_MUF_MAX_TASKS];
} CEcoTaskScheduler1MUF;

static CEcoTaskScheduler1MUF g_xScheduler;

static uint32_t ECOCALLMETHOD CEcoTaskScheduler1MUF_AddRef(IEcoTaskScheduler1MUFPtr_t me) {
    CEcoTaskScheduler1MUF* pCMe = (CEcoTaskScheduler1MUF*)me;
    return me != 0 ? ++pCMe->m_cRef : 0;
}

static uint32_t ECOCALLMETHOD CEcoTaskScheduler1MUF_Release(IEcoTaskScheduler1MUFPtr_t me) {
    CEcoTaskScheduler1MUF* pCMe = (CEcoTaskScheduler1MUF*)me;

    if (me == 0 || pCMe->m_cRef == 0) {
        return 0;
    }
    return --pCMe->m_cRef;
}

static int16_t ECOCALLMETHOD CEcoTaskScheduler1MUF_QueryInterface(IEcoTaskScheduler1MUFPtr_t me,
    const UGUID* riid, voidptr_t* ppv) {
    if (ppv == 0) {
        return -1;
    }
    *ppv = 0;
    if (me == 0 || riid == 0) {
        return -1;
    }
    if (!IsEqualUGUID(riid, &IID_IEcoTaskScheduler1MUF) && !IsEqualUGUID(riid, &IID_IEcoUnknown)) {
        return -1;
    }
    me->pVTbl->AddRef(me);
    *ppv = me;
    return 0;
}

/* Отсортированный по периодам префикс с суммой C/T <= 1
 * Произведение восьми 16-битных периодов помещается в 128 бит
 * Перед сложением проверяем остаток, поэтому насыщения и округления нет */
static uint16_t CEcoTaskScheduler1MUF_CriticalSet(const EcoMUFTask* pTasks, uint16_t count) {
    uint16_t order[ECO_MUF_MAX_TASKS];
    uint16_t critical = 0;
    uint16_t task;
    uint16_t i;
    uint16_t j;
    __uint128_t numerator = 0;
    __uint128_t denominator = 1;
    __uint128_t demand;

    for (i = 0; i < count; ++i) {
        j = i;
        while (j != 0 && pTasks[order[j - 1]].period > pTasks[i].period) {
            order[j] = order[j - 1];
            --j;
        }
        order[j] = i;
    }
    for (i = 0; i < count; ++i) {
        task = order[i];
        demand = denominator * pTasks[task].budget;
        denominator *= pTasks[task].period;
        numerator *= pTasks[task].period;
        if (numerator > denominator - demand) {
            break;
        }
        numerator += demand;
        critical |= (uint16_t)(1U << task);
    }
    return critical;
}

static int16_t ECOCALLMETHOD CEcoTaskScheduler1MUF_Configure(IEcoTaskScheduler1MUFPtr_t me,
    const EcoMUFTask* pTasks, uint16_t count, uint16_t* pCritical) {
    CEcoTaskScheduler1MUF* pCMe = (CEcoTaskScheduler1MUF*)me;
    uint16_t i;

    if (me == 0 || pTasks == 0 || count == 0 || count > ECO_MUF_MAX_TASKS ||
        pCritical == 0 || pCMe->m_InStep) {
        return -1;
    }
    for (i = 0; i < count; ++i) {
        if (pTasks[i].budget == 0 || pTasks[i].budget > pTasks[i].period || pTasks[i].Work == 0) {
            return -1;
        }
    }

    pCMe->m_Critical = CEcoTaskScheduler1MUF_CriticalSet(pTasks, count);
    pCMe->m_Count = count;
    pCMe->m_Tick = 0;
    for (i = 0; i < count; ++i) {
        pCMe->m_Tasks[i].config = pTasks[i];
        pCMe->m_Tasks[i].deadline = pTasks[i].firstRelease;
        pCMe->m_Tasks[i].remaining = 0;
    }
    *pCritical = pCMe->m_Critical;
    return 0;
}

static bool_t CEcoTaskScheduler1MUF_IsMoreUrgent(const CEcoTaskScheduler1MUF* pCMe,
    uint16_t candidate, uint16_t current) {
    const CEcoMUFTask* pA = &pCMe->m_Tasks[candidate];
    const CEcoMUFTask* pB = &pCMe->m_Tasks[current];
    uint16_t aCritical = (pCMe->m_Critical >> candidate) & 1U;
    uint16_t bCritical = (pCMe->m_Critical >> current) & 1U;
    int32_t aSlack = (int32_t)(pA->deadline - pCMe->m_Tick) - pA->remaining;
    int32_t bSlack = (int32_t)(pB->deadline - pCMe->m_Tick) - pB->remaining;

    if (aCritical != bCritical) {
        return aCritical > bCritical;
    }
    if (aSlack != bSlack) {
        return aSlack < bSlack;
    }
    if (pA->config.priority != pB->config.priority) {
        return pA->config.priority > pB->config.priority;
    }
    return pA->release < pB->release;
}

static int16_t ECOCALLMETHOD CEcoTaskScheduler1MUF_Step(IEcoTaskScheduler1MUFPtr_t me, EcoMUFTick* pTick) {
    CEcoTaskScheduler1MUF* pCMe = (CEcoTaskScheduler1MUF*)me;
    CEcoMUFTask* pTask;
    uint16_t i;
    uint16_t bit;

    if (me == 0 || pTick == 0 || pCMe->m_Count == 0 || pCMe->m_InStep ||
        pCMe->m_Tick > (uint64_t)-1 - 65535U) {
        return -1;
    }
    pTick->tick = pCMe->m_Tick;
    pTick->task = ECO_MUF_IDLE;
    pTick->released = 0;
    pTick->completed = 0;
    pTick->missed = 0;
    for (i = 0; i < pCMe->m_Count; ++i) {
        pTask = &pCMe->m_Tasks[i];
        if (pTick->tick == pTask->deadline) {
            bit = (uint16_t)(1U << i);
            if (pTask->remaining != 0) {
                pTick->missed |= bit;
            }
            pTask->release = pTick->tick;
            pTask->deadline += pTask->config.period;
            pTask->remaining = pTask->config.budget;
            pTick->released |= bit;
        }
        if (pTask->remaining != 0 && (pTick->task == ECO_MUF_IDLE ||
                CEcoTaskScheduler1MUF_IsMoreUrgent(pCMe, i, (uint16_t)pTick->task))) {
            pTick->task = (int16_t)i;
        }
    }
    if (pTick->task != ECO_MUF_IDLE) {
        pTask = &pCMe->m_Tasks[pTick->task];
        pCMe->m_InStep = 1;
        pTask->config.Work(pTask->config.pContext, pTick->tick);
        pCMe->m_InStep = 0;
        if (--pTask->remaining == 0) {
            pTick->completed = (uint16_t)(1U << pTick->task);
        }
    }
    ++pCMe->m_Tick;
    return 0;
}

static IEcoTaskScheduler1MUFVTbl g_xSchedulerVTbl = {
    CEcoTaskScheduler1MUF_QueryInterface, CEcoTaskScheduler1MUF_AddRef, CEcoTaskScheduler1MUF_Release,
    CEcoTaskScheduler1MUF_Configure, CEcoTaskScheduler1MUF_Step
};

int16_t ECOCALLMETHOD createCEcoTaskScheduler1MUF(voidptr_t pISystem, voidptr_t pIOuter, voidptr_t* ppv) {
    (void)pISystem;
    if (ppv == 0) {
        return -1;
    }
    *ppv = 0;
    if (pIOuter != 0 || g_xScheduler.m_InStep) {
        return -1;
    }
    if (g_xScheduler.m_cRef == 0) {
        g_xScheduler.m_Count = 0;
        g_xScheduler.m_IInterface.pVTbl = &g_xSchedulerVTbl;
    }
    ++g_xScheduler.m_cRef;
    *ppv = &g_xScheduler.m_IInterface;
    return 0;
}

int16_t ECOCALLMETHOD initCEcoTaskScheduler1MUF(voidptr_t pv, voidptr_t pISystem) {
    (void)pISystem;
    return pv != 0 ? 0 : -1;
}
