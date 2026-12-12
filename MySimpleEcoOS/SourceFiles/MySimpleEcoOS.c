/* Точка входа на основе MySimpleEcoOS из учебного шаблона.
 * Оригинальный шаблон: Copyright (c) 2018 Vladimir Bashev. All rights reserved. */
#include "IdEcoInterfaceBus1.h"
#include "IEcoInterfaceBus1MemExt.h"
#include "IdEcoMemoryManager1.h"
#include "IdEcoIPCCMailbox1.h"
#include "DefEcoIPCCMailbox1BCM283x.h"
#include "IdEcoVFB1.h"
#include "IdEcoTimer1.h"
#include "IdEcoTaskScheduler1MUF.h"
#include "EcoMUFUnitTest.h"

extern char_t __heap_start__;

static int16_t InitMemory(IEcoInterfaceBus1* pIBus, IEcoMemoryManager1** ppManager) {
    IEcoInterfaceBus1MemExt* pExt = 0;
    int16_t result;

    result = pIBus->pVTbl->QueryInterface(pIBus, &IID_IEcoInterfaceBus1MemExt, (void**)&pExt);
    if (result != 0 || pExt == 0) {
        return -1;
    }
    result = pExt->pVTbl->set_Manager(pExt, &CID_EcoMemoryManager1);
    if (result == 0) {
        result = pExt->pVTbl->set_ExpandPool(pExt, 1);
    }
    pExt->pVTbl->Release(pExt);
    if (result != 0) {
        return result;
    }
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMemoryManager1, 0,
        &IID_IEcoMemoryManager1, (void**)ppManager);
    if (result != 0 || *ppManager == 0) {
        return -1;
    }
    return (*ppManager)->pVTbl->Init(*ppManager, &__heap_start__, 0x080000);
}

static int16_t InitVideo(IEcoInterfaceBus1* pIBus, IEcoVBIOS1Video** ppVideo) {
    IEcoIPCCMailbox1* pMailbox = 0;
    IEcoVFB1* pVFB = 0;
    ECO_VFB_1_SCREEN_MODE mode;
    uint32_t buffer[32];
    int16_t result;

    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoIPCCMailbox1, 0,
        &IID_IEcoIPCCMailbox1, (void**)&pMailbox);
    if (result != 0 || pMailbox == 0) {
        return -1;
    }
    result = pMailbox->pVTbl->ProcessingByArgs(pMailbox, ECO_MB_CHANNEL_PROPERTY_ARM, buffer,
        5, ECO_MB_CHANNEL_PROPERTY_SET_PHYSICAL_WIDTH_HEIGHT, 8, 8, 640, 480);
    if (result == 0) {
        result = pMailbox->pVTbl->ProcessingByArgs(pMailbox, ECO_MB_CHANNEL_PROPERTY_ARM, buffer,
            5, ECO_MB_CHANNEL_PROPERTY_SET_VIRTUAL_WIDTH_HEIGHT, 8, 8, 640, 480);
    }
    pMailbox->pVTbl->Release(pMailbox);
    if (result != 0) {
        return result;
    }

    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoVFB1, 0, &IID_IEcoVFB1, (void**)&pVFB);
    if (result != 0 || pVFB == 0) {
        return -1;
    }
    result = pVFB->pVTbl->get_Mode(pVFB, &mode);
    if (result == 0) {
        result = pVFB->pVTbl->Create(pVFB, 0, 0, mode.Width, mode.Height);
    }
    if (result == 0) {
        result = pVFB->pVTbl->QueryInterface(pVFB, &IID_IEcoVBIOS1Video, (void**)ppVideo);
    }
    pVFB->pVTbl->Release(pVFB);
    return result;
}

static void RunUnitTests(void) {
    IEcoComponentFactory* pFactory = GetIEcoComponentFactoryPtr_00000000000000000000000042757331;
    IEcoInterfaceBus1* pIBus = 0;
    IEcoMemoryManager1* pManager = 0;
    IEcoTaskScheduler1MUF* pScheduler = 0;
    IEcoSystemTimer1* pTimer = 0;
    IEcoVBIOS1Video* pVideo = 0;

    if (pFactory->pVTbl->Alloc(pFactory, 0, 0, &IID_IEcoInterfaceBus1, (void**)&pIBus) != 0 || pIBus == 0) {
        return;
    }
    if (pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoMemoryManager1,
            (IEcoUnknown*)GetIEcoComponentFactoryPtr_0000000000000000000000004D656D31) != 0 ||
        InitMemory(pIBus, &pManager) != 0 ||
        pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoIPCCMailbox1,
            (IEcoUnknown*)GetIEcoComponentFactoryPtr_F10BC39A4F2143CF8A1E104650A2C302) != 0 ||
        pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoVFB1,
            (IEcoUnknown*)GetIEcoComponentFactoryPtr_939B1DCDB6404F7D9C072291AF252188) != 0 ||
        InitVideo(pIBus, &pVideo) != 0 || pVideo == 0) {
        goto Release;
    }
    if (pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoTimer1,
            (IEcoUnknown*)GetIEcoComponentFactoryPtr_8DB93F3DF5B947D4A67F7C100B569723) != 0 ||
        pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoTaskScheduler1MUF,
            (IEcoUnknown*)GetIEcoComponentFactoryPtr_7FA49C82710D4D62BACD8BB4058392F6) != 0 ||
        pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoTimer1, 0,
            &IID_IEcoSystemTimer1, (void**)&pTimer) != 0 || pTimer == 0 ||
        pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoTaskScheduler1MUF, 0,
            &IID_IEcoTaskScheduler1MUF, (void**)&pScheduler) != 0 || pScheduler == 0) {
        pVideo->pVTbl->WriteString(pVideo, 0, 0, 2, 1, CHARACTER_ATTRIBUTE_FORE_COLOR_RED,
            "ECO COMPONENT INITIALIZATION FAILED", 35);
        goto Release;
    }
    EcoMUFUnitTest(pScheduler, pTimer, pVideo);

Release:
    if (pScheduler != 0) {
        pScheduler->pVTbl->Release(pScheduler);
    }
    if (pTimer != 0) {
        pTimer->pVTbl->Release(pTimer);
    }
    if (pVideo != 0) {
        pVideo->pVTbl->Release(pVideo);
    }
    if (pManager != 0) {
        pManager->pVTbl->Release(pManager);
    }
    pIBus->pVTbl->Release(pIBus);
}

void EcoMain(IEcoUnknown* pIUnk) {
    (void)pIUnk;
    RunUnitTests();
    for (;;) {
        __asm__ volatile ("wfe");
    }
}
