#ifndef ECO_I_TASK_SCHEDULER_1_MUF_H
#define ECO_I_TASK_SCHEDULER_1_MUF_H

#include "IEcoBase1.h"

/* {60994349-8788-461F-8977-23BCCCD596B8} */
static const UGUID IID_IEcoTaskScheduler1MUF = {0x01, 0x10,
    {0x60, 0x99, 0x43, 0x49, 0x87, 0x88, 0x46, 0x1F, 0x89, 0x77, 0x23, 0xBC, 0xCC, 0xD5, 0x96, 0xB8}};

#define ECO_MUF_MAX_TASKS 8
#define ECO_MUF_IDLE (-1)

/* Один вызов выполняет одну порцию работы и возвращает управление до следующего тика. */
typedef void (ECOCALLMETHOD *EcoMUFWork)(voidptr_t pContext, uint64_t tick);

typedef struct EcoMUFTask {
    uint32_t firstRelease;
    uint16_t period;  /* Относительный срок равен периоду. */
    uint16_t budget;  /* Максимальное число квантов на один запуск. */
    int16_t priority;
    EcoMUFWork Work;
    voidptr_t pContext;
} EcoMUFTask;

/* Биты соответствуют индексам задач из Configure. */
typedef struct EcoMUFTick {
    uint64_t tick;
    int16_t task;
    uint16_t released;
    uint16_t completed;
    uint16_t missed;
} EcoMUFTick;

typedef struct IEcoTaskScheduler1MUF* IEcoTaskScheduler1MUFPtr_t;
typedef struct IEcoTaskScheduler1MUFVTbl {
    int16_t (ECOCALLMETHOD *QueryInterface)(IEcoTaskScheduler1MUFPtr_t me, const UGUID* riid, voidptr_t* ppv);
    uint32_t (ECOCALLMETHOD *AddRef)(IEcoTaskScheduler1MUFPtr_t me);
    uint32_t (ECOCALLMETHOD *Release)(IEcoTaskScheduler1MUFPtr_t me);

    /* Копирует параметры, назначает критичность и сбрасывает время на 0. */
    int16_t (ECOCALLMETHOD *Configure)(IEcoTaskScheduler1MUFPtr_t me, const EcoMUFTask* pTasks,
        uint16_t count, uint16_t* pCritical);
    /* Обрабатывает выпуски и сроки, выбирает задачу и выполняет один квант. */
    int16_t (ECOCALLMETHOD *Step)(IEcoTaskScheduler1MUFPtr_t me, EcoMUFTick* pTick);
} IEcoTaskScheduler1MUFVTbl;

interface IEcoTaskScheduler1MUF {
    IEcoTaskScheduler1MUFVTbl* pVTbl;
} IEcoTaskScheduler1MUF;

#endif
