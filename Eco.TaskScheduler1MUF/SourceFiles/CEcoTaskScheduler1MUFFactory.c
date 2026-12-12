/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   CEcoTaskScheduler1MUFFactory
 * </сводка>
 *
 * <описание>
 *   Данный заголовок описывает реализацию фабрики для компонента
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#include "CEcoTaskScheduler1MUF.h"
#include "CEcoTaskScheduler1MUFFactory.h"

/*
 *
 * <сводка>
 *   Функция QueryInterface
 * </сводка>
 *
 * <описание>
 *   Функция возвращает указатель на интерфейс
 * </описание>
 *
 */
static int16_t ECOCALLMETHOD CEcoTaskScheduler1MUFFactory_QueryInterface(IEcoComponentFactory* me, const UGUID* riid, void** ppv) {
    if (ppv == 0) {
        return -1;
    }
    *ppv = 0;
    if (me == 0 || riid == 0) {
        return -1;
    }
    if ( IsEqualUGUID(riid, &IID_IEcoUnknown) || IsEqualUGUID(riid, &IID_IEcoComponentFactory) ) {
        *ppv = me;
    }
    else {
        *ppv = 0;
        return -1;
    }
    me->pVTbl->AddRef(me);

    return 0;
}

/*
 *
 * <сводка>
 *   Функция AddRef
 * </сводка>
 *
 * <описание>
 *   Функция увеличивает количество ссылок на интерфейс
 * </описание>
 *
 */
static uint32_t ECOCALLMETHOD CEcoTaskScheduler1MUFFactory_AddRef(/* in */ IEcoComponentFactory* me) {
    CEcoTaskScheduler1MUFFactory* pCMe = (CEcoTaskScheduler1MUFFactory*)me;

    if (me == 0 ) {
        return -1;
    }

    return atomicincrement_int32_t(&pCMe->m_cRef);
}

/*
 *
 * <сводка>
 *   Функция Release
 * </сводка>
 *
 * <описание>
 *   Функция уменьшает количество ссылок на интерфейс
 * </описание>
 *
 */
static uint32_t ECOCALLMETHOD CEcoTaskScheduler1MUFFactory_Release(/* in */ IEcoComponentFactory* me) {
    CEcoTaskScheduler1MUFFactory* pCMe = (CEcoTaskScheduler1MUFFactory*)me;

    if (me == 0 ) {
        return -1;
    }

    /* Уменьшение счетчика ссылок на компонент */
    atomicdecrement_int32_t(&pCMe->m_cRef);

    /* В случае обнуления счетчика, освобождение данных экземпляра */
    if ( pCMe->m_cRef == 0 ) {
        //deleteCEcoTaskScheduler1MUFFactory(&pCMe->m_VtblICF);
        return 0;
    }
    return pCMe->m_cRef;
}

/*
 *
 * <сводка>
 *   Функция Init
 * </сводка>
 *
 * <описание>
 *   Функция инициализирует компонент с параметрами
 * </описание>
 *
 */
static int16_t ECOCALLMETHOD CEcoTaskScheduler1MUFFactory_Init(/* in */ struct IEcoComponentFactory* me, /* in */ struct IEcoUnknown *pIUnkSystem, /* in */ void* pv) {
    CEcoTaskScheduler1MUFFactory* pCMe = (CEcoTaskScheduler1MUFFactory*)me;
    int16_t result = -1;

    if (me == 0 ) {
        return -1;
    }

    /* Инициализация компонента */
    result = pCMe->m_pInitInstance(pv, pIUnkSystem);

    return result;
}

/*
 *
 * <сводка>
 *   Функция Alloc
 * </сводка>
 *
 * <описание>
 *   Функция создает компонент
 * </описание>
 *
 */
static int16_t ECOCALLMETHOD CEcoTaskScheduler1MUFFactory_Alloc(/* in */ struct IEcoComponentFactory* me, /* in */ struct IEcoUnknown *pISystem, /* in */ struct IEcoUnknown *pIUnknownOuter, /* in */ const UGUID* riid, /* out */ void** ppv) {
    CEcoTaskScheduler1MUFFactory* pCMe = (CEcoTaskScheduler1MUFFactory*)me;
    IEcoUnknown* pIUnk = 0;
    int16_t result = -1;

    if (ppv == 0) {
        return -1;
    }
    *ppv = 0;
    if (me == 0 || riid == 0 || pIUnknownOuter != 0) {
        return -1;
    }

    /* Создание компонента */
    result = pCMe->m_pInstance(pISystem, pIUnknownOuter, (void**)&pIUnk);
    if ( result != 0 || pIUnk == 0) {
        return -1;
    }

    /* Инициализация компонента */
    result = me->pVTbl->Init(me, pISystem, pIUnk);
    if (result == 0) {
        result = pIUnk->pVTbl->QueryInterface(pIUnk, riid, ppv);
    }

    /* Уменьшение ссылки запрошенной Фабрикой компонентов */
    pIUnk->pVTbl->Release(pIUnk);

    return result;
}

/*
 *
 * <сводка>
 *   Функция get_Name
 * </сводка>
 *
 * <описание>
 *   Функция возвращает наименование компонента
 * </описание>
 *
 */
static char_t* ECOCALLMETHOD CEcoTaskScheduler1MUFFactory_get_Name(/* in */ struct IEcoComponentFactory* me) {
    CEcoTaskScheduler1MUFFactory* pCMe = (CEcoTaskScheduler1MUFFactory*)me;

    if (me == 0 ) {
        return 0;
    }

    return pCMe->m_Name;
}

/*
 *
 * <сводка>
 *   Функция get_Version
 * </сводка>
 *
 * <описание>
 *   Функция возвращает версию компонента
 * </описание>
 *
 */
static char_t* ECOCALLMETHOD CEcoTaskScheduler1MUFFactory_get_Version(/* in */ struct IEcoComponentFactory* me) {
    CEcoTaskScheduler1MUFFactory* pCMe = (CEcoTaskScheduler1MUFFactory*)me;

    if (me == 0 ) {
        return 0;
    }

    return pCMe->m_Version;
}

/*
 *
 * <сводка>
 *   Функция get_Manufacturer
 * </сводка>
 *
 * <описание>
 *   Функция возвращает наименование производителя компонента
 * </описание>
 *
 */
static char_t* ECOCALLMETHOD CEcoTaskScheduler1MUFFactory_get_Manufacturer(/* in */ struct IEcoComponentFactory* me) {
    CEcoTaskScheduler1MUFFactory* pCMe = (CEcoTaskScheduler1MUFFactory*)me;

    if (me == 0 ) {
        return 0;
    }

    return pCMe->m_Manufacturer;
}

/* Create Virtual Table */
IEcoComponentFactoryVTbl g_x7FA49C82710D4D62BACD8BB4058392F6FactoryVTbl = {
    CEcoTaskScheduler1MUFFactory_QueryInterface,
    CEcoTaskScheduler1MUFFactory_AddRef,
    CEcoTaskScheduler1MUFFactory_Release,
    CEcoTaskScheduler1MUFFactory_Alloc,
    CEcoTaskScheduler1MUFFactory_Init,
    CEcoTaskScheduler1MUFFactory_get_Name,
    CEcoTaskScheduler1MUFFactory_get_Version,
    CEcoTaskScheduler1MUFFactory_get_Manufacturer
};

/*
 *
 * <сводка>
 *   Функция Create
 * </сводка>
 *
 * <описание>
 *   Функция 
 * </описание>
 *
 */
CEcoTaskScheduler1MUFFactory g_x7FA49C82710D4D62BACD8BB4058392F6Factory = {
    &g_x7FA49C82710D4D62BACD8BB4058392F6FactoryVTbl,
    0,
    createCEcoTaskScheduler1MUF,
    initCEcoTaskScheduler1MUF,
    "Eco.TaskScheduler1MUF",
    "1.0.0.0",
    ""
};

#ifdef ECO_DLL
ECO_EXPORT IEcoComponentFactory* ECOCALLMETHOD GetIEcoComponentFactoryPtr() {
    return (IEcoComponentFactory*)&g_x7FA49C82710D4D62BACD8BB4058392F6Factory;
};
#elif ECO_LIB
IEcoComponentFactory* GetIEcoComponentFactoryPtr_7FA49C82710D4D62BACD8BB4058392F6 = (IEcoComponentFactory*)&g_x7FA49C82710D4D62BACD8BB4058392F6Factory;
#endif
