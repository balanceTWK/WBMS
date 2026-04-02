/*
 * Copyright (c) 2022, ArtInChip Technology Co., Ltd
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Authors: weilin.peng@artinchip.com
 */

#include <rtthread.h>
#include <rtdevice.h>
#ifdef RT_USING_ULOG
#include <ulog.h>
#endif

#ifdef RT_USING_FINSH
#include <finsh.h>
#include <stdlib.h>
#include <string.h>
#include <rthw.h>
#include <csi_core.h>

#ifndef AES_PERF_MBEDTLS_AVAILABLE
#define AES_PERF_MBEDTLS_AVAILABLE 0
#endif

#if defined(__has_include)
#if __has_include(<mbedtls/aes.h>)
#include <mbedtls/aes.h>
#undef AES_PERF_MBEDTLS_AVAILABLE
#define AES_PERF_MBEDTLS_AVAILABLE 1
#elif __has_include("../../../packages/third-party/awtk-ui/awtk/3rd/mbedtls/include/mbedtls/aes.h")
#include "../../../packages/third-party/awtk-ui/awtk/3rd/mbedtls/include/mbedtls/aes.h"
#undef AES_PERF_MBEDTLS_AVAILABLE
#define AES_PERF_MBEDTLS_AVAILABLE 1
#endif
#endif

#ifndef AES_PERF_HWCRYPTO_AVAILABLE
#define AES_PERF_HWCRYPTO_AVAILABLE 0
#endif

#if defined(__has_include)
#if __has_include(<hwcrypto.h>) && __has_include(<hw_symmetric.h>)
#include <hwcrypto.h>
#include <hw_symmetric.h>
#undef AES_PERF_HWCRYPTO_AVAILABLE
#define AES_PERF_HWCRYPTO_AVAILABLE 1
#elif __has_include("../../../kernel/rt-thread/components/drivers/hwcrypto/hwcrypto.h") && \
    __has_include("../../../kernel/rt-thread/components/drivers/hwcrypto/hw_symmetric.h")
#include "../../../kernel/rt-thread/components/drivers/hwcrypto/hwcrypto.h"
#include "../../../kernel/rt-thread/components/drivers/hwcrypto/hw_symmetric.h"
#undef AES_PERF_HWCRYPTO_AVAILABLE
#define AES_PERF_HWCRYPTO_AVAILABLE 1
#endif
#endif

extern void (*trap_c_callback)(void);
#endif

#ifdef AIC_AB_SYSTEM_INTERFACE
#include <absystem.h>
#include <stdlib.h>
#include <stdio.h>
#include <dfs.h>
#include <dfs_fs.h>
#endif

#include "app_localdata.h"
#include "app_lwip.h"
#include "app_mqtt.h"
#include "app_turmass.h"

#ifdef RT_USING_FINSH
#define PD_IRQ_IN_PIN_NAME         "PD.15"
#define PD_IRQ_GEN_PIN_NAME        "PD.16"
#define PD_IRQ_MIRROR_PIN_NAME     "PD.17"

static volatile rt_bool_t g_pd_irq_test_running = RT_FALSE;
static volatile rt_uint8_t g_pd16_level = PIN_LOW;
static volatile rt_uint8_t g_pd17_level = PIN_LOW;
static volatile rt_uint32_t g_pd15_irq_count = 0;
static volatile rt_uint64_t g_math_bench_sink = 0;
static rt_uint32_t g_toggle_half_period_us = 100;
static rt_thread_t g_pd_irq_thread = RT_NULL;
static rt_base_t g_pd_irq_in_pin = -1;
static rt_base_t g_pd_irq_gen_pin = -1;
static rt_base_t g_pd_irq_mirror_pin = -1;

#define PMP_TEST_ENTRY_IDX          0U
#define PMP_SWAP_ENTRY_IDX          1U
#define PMP_TEST_ADDR_START         0x20000000UL
#define PMP_TEST_ADDR_END           0x20001000UL
#define PMP_TEST_ADDR_SIZE          (PMP_TEST_ADDR_END - PMP_TEST_ADDR_START)
#define RV_MSTATUS_MPP_MASK         (0x3UL << 11)
#define RV_MSTATUS_MPRV             (0x1UL << 17)

static volatile rt_uint32_t g_pmp_exception_count = 0;
static volatile rt_uint32_t g_pmp_last_mcause = 0;
static volatile rt_uint32_t g_pmp_last_mtval = 0;
static volatile rt_uint32_t g_pmp_last_mepc = 0;
static volatile rt_bool_t g_pmp_fault_armed = RT_FALSE;
static volatile rt_bool_t g_pmp_region_enabled = RT_FALSE;
static volatile rt_bool_t g_pmp_region_locked = RT_FALSE;
static rt_thread_t g_pmp_user_thread = RT_NULL;

static volatile rt_uint32_t g_pmu_exception_total = 0;
static volatile rt_uint32_t g_pmu_exception_pmp_violation = 0;
static volatile rt_uint32_t g_pmu_exception_illegal_inst = 0;
static volatile rt_uint32_t g_pmu_exception_bus_error = 0;
static volatile rt_uint32_t g_pmu_exception_other = 0;
static volatile rt_uint32_t g_pmu_last_mcause = 0;
static volatile rt_uint32_t g_pmu_last_mtval = 0;
static volatile rt_uint32_t g_pmu_last_mepc = 0;

struct pmp_bench_ctx
{
    rt_sem_t sem_a;
    rt_sem_t sem_b;
    rt_sem_t sem_done;
    rt_uint32_t loops;
    rt_bool_t do_pmp_swap;
};

static rt_uint64_t read_mcycle64(void)
{
    rt_uint32_t hi1;
    rt_uint32_t lo;
    rt_uint32_t hi2;

    do
    {
        hi1 = __get_MCYCLEH();
        lo = __get_MCYCLE();
        hi2 = __get_MCYCLEH();
    } while (hi1 != hi2);

    return (((rt_uint64_t)hi2) << 32) | lo;
}

static const char *pmu_exception_cause_name(rt_uint32_t cause_code)
{
    switch (cause_code)
    {
    case 0U: return "instr_addr_misaligned";
    case 1U: return "instr_access_fault";
    case 2U: return "illegal_instruction";
    case 3U: return "breakpoint";
    case 4U: return "load_addr_misaligned";
    case 5U: return "load_access_fault";
    case 6U: return "store_addr_misaligned";
    case 7U: return "store_access_fault";
    case 8U: return "ecall_u";
    case 9U: return "ecall_s";
    case 11U: return "ecall_m";
    case 12U: return "instr_page_fault";
    case 13U: return "load_page_fault";
    case 15U: return "store_page_fault";
    default: return "other";
    }
}

static rt_bool_t pmu_exception_is_pmp_violation(rt_uint32_t cause_code, rt_uint32_t mtval)
{
    if ((cause_code != 1U) && (cause_code != 5U) && (cause_code != 7U) &&
        (cause_code != 12U) && (cause_code != 13U) && (cause_code != 15U))
    {
        return RT_FALSE;
    }

    if (g_pmp_fault_armed)
    {
        return RT_TRUE;
    }

    if (g_pmp_region_enabled &&
        (mtval >= PMP_TEST_ADDR_START) && (mtval < PMP_TEST_ADDR_END))
    {
        return RT_TRUE;
    }

    return RT_FALSE;
}

static void pmu_exception_trap_hook(void)
{
    rt_uint32_t mcause = __get_MCAUSE();
    rt_uint32_t mtval = __get_MTVAL();
    rt_uint32_t mepc = __get_MEPC();
    rt_uint32_t cause_code = mcause & 0x3FFU;

    g_pmu_last_mcause = mcause;
    g_pmu_last_mtval = mtval;
    g_pmu_last_mepc = mepc;
    g_pmu_exception_total++;

    g_pmp_last_mcause = mcause;
    g_pmp_last_mtval = mtval;
    g_pmp_last_mepc = mepc;

    if (cause_code == 2U)
    {
        g_pmu_exception_illegal_inst++;
    }
    else if (pmu_exception_is_pmp_violation(cause_code, mtval))
    {
        g_pmu_exception_pmp_violation++;
    }
    else if ((cause_code == 1U) || (cause_code == 5U) || (cause_code == 7U))
    {
        g_pmu_exception_bus_error++;
    }
    else
    {
        g_pmu_exception_other++;
    }

    if (g_pmp_fault_armed &&
        ((cause_code == 1U) || (cause_code == 5U) || (cause_code == 7U)))
    {
        g_pmp_exception_count++;
    }
}

static void pmp_trap_hook_install(void)
{
    trap_c_callback = pmu_exception_trap_hook;
}

static int pmu_exception_show(int argc, char *argv[])
{
    rt_uint32_t cause_code = g_pmu_last_mcause & 0x3FFU;

    if ((argc >= 2) && !strcmp(argv[1], "clear"))
    {
        g_pmu_exception_total = 0;
        g_pmu_exception_pmp_violation = 0;
        g_pmu_exception_illegal_inst = 0;
        g_pmu_exception_bus_error = 0;
        g_pmu_exception_other = 0;
        g_pmu_last_mcause = 0;
        g_pmu_last_mtval = 0;
        g_pmu_last_mepc = 0;
        rt_kprintf("pmu_exception_show: counters cleared\n");
        return RT_EOK;
    }

    rt_kprintf("PMU exception counters (cumulative):\n");
    rt_kprintf("  total              : %lu\n", (unsigned long)g_pmu_exception_total);
    rt_kprintf("  pmp_violation      : %lu\n", (unsigned long)g_pmu_exception_pmp_violation);
    rt_kprintf("  illegal_instruction: %lu\n", (unsigned long)g_pmu_exception_illegal_inst);
    rt_kprintf("  bus_error          : %lu\n", (unsigned long)g_pmu_exception_bus_error);
    rt_kprintf("  other_hw_exception : %lu\n", (unsigned long)g_pmu_exception_other);
    rt_kprintf("  last: mcause=0x%08lx (%s) mtval=0x%08lx mepc=0x%08lx\n",
               (unsigned long)g_pmu_last_mcause,
               pmu_exception_cause_name(cause_code),
               (unsigned long)g_pmu_last_mtval,
               (unsigned long)g_pmu_last_mepc);
    rt_kprintf("Usage: pmu_exception_show [clear]\n");

    return RT_EOK;
}
MSH_CMD_EXPORT(pmu_exception_show, show cumulative hardware exception counters in PMU);

static void pmp_region_config(rt_bool_t lock_region)
{
    mpu_region_attr_t attr;

    memset(&attr, 0, sizeof(attr));
    attr.r = 0U;
    attr.w = 0U;
    attr.x = 0U;
    attr.a = ADDRESS_MATCHING_NAPOT;
    attr.l = lock_region ? 1U : 0U;

    csi_mpu_config_region(PMP_TEST_ENTRY_IDX,
                          PMP_TEST_ADDR_START,
                          REGION_SIZE_4KB,
                          attr,
                          1U);

    g_pmp_region_enabled = RT_TRUE;
    g_pmp_region_locked = lock_region;
}

static void pmp_region_disable(void)
{
    if (!g_pmp_region_enabled)
    {
        return;
    }

    if (g_pmp_region_locked)
    {
        rt_kprintf("pmp_test: region is locked, cannot disable until reset\n");
        return;
    }

    csi_mpu_disable_region(PMP_TEST_ENTRY_IDX);
    g_pmp_region_enabled = RT_FALSE;
}

static rt_uint32_t pmp_read_as_u_mode_emulation(rt_uint32_t addr)
{
    rt_uint32_t value;
    rt_uint32_t mstatus = __get_MSTATUS();
    rt_uint32_t forced = (mstatus | RV_MSTATUS_MPRV) & (~RV_MSTATUS_MPP_MASK);

    __set_MSTATUS(forced);
    __asm volatile("lw %0, 0(%1)" : "=r"(value) : "r"(addr) : "memory");
    __set_MSTATUS(mstatus);

    return value;
}

static void pmp_user_probe_entry(void *parameter)
{
    RT_UNUSED(parameter);

    rt_kprintf("pmp_test: low-priv task start, try read 0x%08lx\n", (unsigned long)PMP_TEST_ADDR_START);
    g_pmp_fault_armed = RT_TRUE;

    /*
     * Run a load under MPRV=1, MPP=U so memory permission checks follow U-mode.
     * On this BSP, a fault enters trap_c() and halts by design.
     */
    {
        volatile rt_uint32_t probe_value = pmp_read_as_u_mode_emulation(PMP_TEST_ADDR_START);
        g_pmp_fault_armed = RT_FALSE;
        rt_kprintf("pmp_test: unexpected read success, value=0x%08lx\n", (unsigned long)probe_value);
    }

    g_pmp_user_thread = RT_NULL;
}

static void pmp_bench_thread_a(void *parameter)
{
    struct pmp_bench_ctx *ctx = (struct pmp_bench_ctx *)parameter;
    rt_uint32_t i;

    for (i = 0; i < ctx->loops; i++)
    {
        rt_sem_take(ctx->sem_a, RT_WAITING_FOREVER);
        if (ctx->do_pmp_swap)
        {
            rt_uint8_t cfg = __get_PMPxCFG(PMP_SWAP_ENTRY_IDX);
            __set_PMPxCFG(PMP_SWAP_ENTRY_IDX, cfg);
        }
        rt_sem_release(ctx->sem_b);
    }
}

static void pmp_bench_thread_b(void *parameter)
{
    struct pmp_bench_ctx *ctx = (struct pmp_bench_ctx *)parameter;
    rt_uint32_t i;

    for (i = 0; i < ctx->loops; i++)
    {
        rt_sem_take(ctx->sem_b, RT_WAITING_FOREVER);
        if (ctx->do_pmp_swap)
        {
            rt_uint8_t cfg = __get_PMPxCFG(PMP_SWAP_ENTRY_IDX);
            __set_PMPxCFG(PMP_SWAP_ENTRY_IDX, cfg);
        }
        rt_sem_release(ctx->sem_a);
    }

    rt_sem_release(ctx->sem_done);
}

static rt_err_t pmp_run_switch_bench(rt_uint32_t loops,
                                     rt_bool_t do_pmp_swap,
                                     rt_uint64_t *delta_cycles)
{
    struct pmp_bench_ctx ctx;
    rt_thread_t thread_a;
    rt_thread_t thread_b;
    rt_uint64_t start;
    rt_uint64_t end;

    memset(&ctx, 0, sizeof(ctx));
    ctx.loops = loops;
    ctx.do_pmp_swap = do_pmp_swap;

    ctx.sem_a = rt_sem_create("pma", 0, RT_IPC_FLAG_FIFO);
    ctx.sem_b = rt_sem_create("pmb", 0, RT_IPC_FLAG_FIFO);
    ctx.sem_done = rt_sem_create("pmd", 0, RT_IPC_FLAG_FIFO);
    if ((ctx.sem_a == RT_NULL) || (ctx.sem_b == RT_NULL) || (ctx.sem_done == RT_NULL))
    {
        if (ctx.sem_a) rt_sem_delete(ctx.sem_a);
        if (ctx.sem_b) rt_sem_delete(ctx.sem_b);
        if (ctx.sem_done) rt_sem_delete(ctx.sem_done);
        return -RT_ENOMEM;
    }

    thread_a = rt_thread_create("pma", pmp_bench_thread_a, &ctx, 1024, 20, 5);
    thread_b = rt_thread_create("pmb", pmp_bench_thread_b, &ctx, 1024, 20, 5);
    if ((thread_a == RT_NULL) || (thread_b == RT_NULL))
    {
        if (thread_a) rt_thread_delete(thread_a);
        if (thread_b) rt_thread_delete(thread_b);
        rt_sem_delete(ctx.sem_a);
        rt_sem_delete(ctx.sem_b);
        rt_sem_delete(ctx.sem_done);
        return -RT_ENOMEM;
    }

    rt_thread_startup(thread_a);
    rt_thread_startup(thread_b);

    start = read_mcycle64();
    rt_sem_release(ctx.sem_a);
    rt_sem_take(ctx.sem_done, RT_WAITING_FOREVER);
    end = read_mcycle64();

    *delta_cycles = end - start;

    rt_sem_delete(ctx.sem_a);
    rt_sem_delete(ctx.sem_b);
    rt_sem_delete(ctx.sem_done);

    return RT_EOK;
}

static int pmp_test(int argc, char *argv[])
{
    if (argc < 2)
    {
        rt_kprintf("Usage:\n");
        rt_kprintf("  pmp_test setup [lock]\n");
        rt_kprintf("  pmp_test clear\n");
        rt_kprintf("  pmp_test run\n");
        rt_kprintf("  pmp_test query\n");
        rt_kprintf("  pmp_test bench [loops]\n");
        rt_kprintf("Range: 0x%08lx ~ 0x%08lx\n",
                   (unsigned long)PMP_TEST_ADDR_START,
                   (unsigned long)PMP_TEST_ADDR_END);
        rt_kprintf("Warning: run may halt in trap_c() after fault on this BSP.\n");
        return -RT_ERROR;
    }

    if (!strcmp(argv[1], "setup"))
    {
        rt_bool_t lock_region = RT_FALSE;

        if ((argc >= 3) && !strcmp(argv[2], "lock"))
        {
            lock_region = RT_TRUE;
        }

        pmp_trap_hook_install();
        pmp_region_config(lock_region);
        rt_kprintf("pmp_test: entry%u enabled, cfg=0x%02x addr=0x%08lx lock=%d\n",
                   (unsigned)PMP_TEST_ENTRY_IDX,
                   (unsigned)__get_PMPxCFG(PMP_TEST_ENTRY_IDX),
                   (unsigned long)__get_PMPADDRx(PMP_TEST_ENTRY_IDX),
                   lock_region ? 1 : 0);
        rt_kprintf("pmp_test: deny U access to [0x%08lx, 0x%08lx).\n",
                   (unsigned long)PMP_TEST_ADDR_START,
                   (unsigned long)PMP_TEST_ADDR_END);
        return RT_EOK;
    }

    if (!strcmp(argv[1], "clear"))
    {
        pmp_region_disable();
        rt_kprintf("pmp_test: entry%u disabled=%d\n",
                   (unsigned)PMP_TEST_ENTRY_IDX,
                   g_pmp_region_enabled ? 0 : 1);
        return RT_EOK;
    }

    if (!strcmp(argv[1], "run"))
    {
        if (!g_pmp_region_enabled)
        {
            rt_kprintf("pmp_test: run 'pmp_test setup' first\n");
            return -RT_ERROR;
        }

        if (g_pmp_user_thread != RT_NULL)
        {
            rt_kprintf("pmp_test: user probe already running\n");
            return -RT_EBUSY;
        }

        g_pmp_user_thread = rt_thread_create("pmpu",
                                             pmp_user_probe_entry,
                                             RT_NULL,
                                             1024,
                                             19,
                                             5);
        if (g_pmp_user_thread == RT_NULL)
        {
            rt_kprintf("pmp_test: create low-priv task failed\n");
            return -RT_ENOMEM;
        }

        rt_thread_startup(g_pmp_user_thread);
        return RT_EOK;
    }

    if (!strcmp(argv[1], "query"))
    {
        rt_kprintf("pmp_test: ex_count=%lu mcause=0x%08lx mtval=0x%08lx mepc=0x%08lx\n",
                   (unsigned long)g_pmp_exception_count,
                   (unsigned long)g_pmp_last_mcause,
                   (unsigned long)g_pmp_last_mtval,
                   (unsigned long)g_pmp_last_mepc);
        rt_kprintf("pmp_test: pmpcfg0=0x%08lx pmpaddr0=0x%08lx\n",
                   (unsigned long)__get_PMPCFG0(),
                   (unsigned long)__get_PMPADDR0());
        return RT_EOK;
    }

    if (!strcmp(argv[1], "bench"))
    {
        rt_uint32_t loops = 2000U;
        rt_uint64_t base_cycles = 0ULL;
        rt_uint64_t pmp_cycles = 0ULL;
        rt_uint64_t delta_cycles = 0ULL;
        rt_uint32_t per_switch_x100 = 0U;
        rt_err_t ret;

        if (argc >= 3)
        {
            int value = atoi(argv[2]);
            if (value > 0)
            {
                loops = (rt_uint32_t)value;
            }
        }

        ret = pmp_run_switch_bench(loops, RT_FALSE, &base_cycles);
        if (ret != RT_EOK)
        {
            rt_kprintf("pmp_test: bench base failed: %d\n", ret);
            return -RT_ERROR;
        }

        ret = pmp_run_switch_bench(loops, RT_TRUE, &pmp_cycles);
        if (ret != RT_EOK)
        {
            rt_kprintf("pmp_test: bench pmp failed: %d\n", ret);
            return -RT_ERROR;
        }

        if (pmp_cycles >= base_cycles)
        {
            delta_cycles = pmp_cycles - base_cycles;
        }
        else
        {
            delta_cycles = 0ULL;
        }

        if (loops > 0U)
        {
            per_switch_x100 = (rt_uint32_t)((delta_cycles * 100ULL) / ((rt_uint64_t)loops * 2ULL));
        }

        rt_kprintf("pmp_test: loops=%u\n", loops);
        rt_kprintf("pmp_test: no_pmp_swap cycles=0x%08lx%08lx\n",
                   (unsigned long)(base_cycles >> 32),
                   (unsigned long)(base_cycles & 0xFFFFFFFFULL));
        rt_kprintf("pmp_test: with_pmp_swap cycles=0x%08lx%08lx\n",
                   (unsigned long)(pmp_cycles >> 32),
                   (unsigned long)(pmp_cycles & 0xFFFFFFFFULL));
        rt_kprintf("pmp_test: delta cycles=0x%08lx%08lx, per_switch_delta=%u.%02u cycles\n",
                   (unsigned long)(delta_cycles >> 32),
                   (unsigned long)(delta_cycles & 0xFFFFFFFFULL),
                   (unsigned)(per_switch_x100 / 100U),
                   (unsigned)(per_switch_x100 % 100U));
        return RT_EOK;
    }

    rt_kprintf("pmp_test: unknown command %s\n", argv[1]);
    return -RT_ERROR;
}
MSH_CMD_EXPORT(pmp_test, PMP isolation test and context-switch overhead benchmark);

#define AES_PERF_DEF_REPEAT         100U
#define AES_PERF_DEF_DATA_LEN       1024U
#define AES_PERF_KEY_LEN            16U
#define AES_PERF_IV_LEN             16U

RT_WEAK int atbmwifi_aes_128_cbc_encrypt(const rt_uint8_t *key,
                                         const rt_uint8_t *iv,
                                         rt_uint8_t *data,
                                         rt_size_t data_len);
RT_WEAK int atbmwifi_aes_128_cbc_decrypt(const rt_uint8_t *key,
                                         const rt_uint8_t *iv,
                                         rt_uint8_t *data,
                                         rt_size_t data_len);

static rt_uint64_t cycles_to_us(rt_uint64_t cycles);

static rt_err_t aes_cbc_sw_mbedtls(const rt_uint8_t *plain,
                                   rt_size_t data_len,
                                   rt_uint32_t repeat,
                                   const rt_uint8_t key[AES_PERF_KEY_LEN],
                                   const rt_uint8_t iv[AES_PERF_IV_LEN],
                                   rt_uint64_t *enc_us,
                                   rt_uint64_t *dec_us)
{
#if AES_PERF_MBEDTLS_AVAILABLE
    mbedtls_aes_context enc_ctx;
    mbedtls_aes_context dec_ctx;
    rt_uint8_t *work = RT_NULL;
    rt_uint64_t enc_cycles = 0ULL;
    rt_uint64_t dec_cycles = 0ULL;
    rt_uint32_t i;

    mbedtls_aes_init(&enc_ctx);
    mbedtls_aes_init(&dec_ctx);

    if (mbedtls_aes_setkey_enc(&enc_ctx, key, 128) != 0)
    {
        mbedtls_aes_free(&enc_ctx);
        mbedtls_aes_free(&dec_ctx);
        return -RT_ERROR;
    }

    if (mbedtls_aes_setkey_dec(&dec_ctx, key, 128) != 0)
    {
        mbedtls_aes_free(&enc_ctx);
        mbedtls_aes_free(&dec_ctx);
        return -RT_ERROR;
    }

    work = (rt_uint8_t *)rt_malloc(data_len);
    if (work == RT_NULL)
    {
        mbedtls_aes_free(&enc_ctx);
        mbedtls_aes_free(&dec_ctx);
        return -RT_ENOMEM;
    }

    for (i = 0; i < repeat; i++)
    {
        rt_uint8_t iv_enc[AES_PERF_IV_LEN];
        rt_uint8_t iv_dec[AES_PERF_IV_LEN];
        rt_uint64_t start;
        rt_uint64_t end;

        rt_memcpy(work, plain, data_len);
        rt_memcpy(iv_enc, iv, AES_PERF_IV_LEN);

        start = read_mcycle64();
        if (mbedtls_aes_crypt_cbc(&enc_ctx, MBEDTLS_AES_ENCRYPT, data_len, iv_enc, work, work) != 0)
        {
            rt_free(work);
            mbedtls_aes_free(&enc_ctx);
            mbedtls_aes_free(&dec_ctx);
            return -RT_ERROR;
        }
        end = read_mcycle64();
        enc_cycles += (end - start);

        rt_memcpy(iv_dec, iv, AES_PERF_IV_LEN);
        start = read_mcycle64();
        if (mbedtls_aes_crypt_cbc(&dec_ctx, MBEDTLS_AES_DECRYPT, data_len, iv_dec, work, work) != 0)
        {
            rt_free(work);
            mbedtls_aes_free(&enc_ctx);
            mbedtls_aes_free(&dec_ctx);
            return -RT_ERROR;
        }
        end = read_mcycle64();
        dec_cycles += (end - start);

        if (rt_memcmp(work, plain, data_len) != 0)
        {
            rt_free(work);
            mbedtls_aes_free(&enc_ctx);
            mbedtls_aes_free(&dec_ctx);
            return -RT_ERROR;
        }
    }

    rt_free(work);
    mbedtls_aes_free(&enc_ctx);
    mbedtls_aes_free(&dec_ctx);

    *enc_us = cycles_to_us(enc_cycles / repeat);
    *dec_us = cycles_to_us(dec_cycles / repeat);
    return RT_EOK;
#else
    RT_UNUSED(plain);
    RT_UNUSED(data_len);
    RT_UNUSED(repeat);
    RT_UNUSED(key);
    RT_UNUSED(iv);
    RT_UNUSED(enc_us);
    RT_UNUSED(dec_us);
    return -RT_ENOSYS;
#endif
}

static rt_uint64_t cycles_to_us(rt_uint64_t cycles)
{
#ifdef AIC_CLK_CPU_FREQ
    return (cycles * 1000000ULL) / (rt_uint64_t)AIC_CLK_CPU_FREQ;
#else
    return (cycles * 1000000ULL) / 480000000ULL;
#endif
}

static rt_uint32_t throughput_x100(rt_size_t data_len, rt_uint64_t avg_us)
{
    rt_uint64_t num;
    rt_uint64_t den;

    if (avg_us == 0ULL)
    {
        return 0U;
    }

    num = (rt_uint64_t)data_len * 1000000ULL * 100ULL;
    den = avg_us * 1024ULL * 1024ULL;

    return (rt_uint32_t)(num / den);
}

static rt_err_t aes_cbc_hw_bench(const rt_uint8_t *plain,
                                 rt_size_t data_len,
                                 rt_uint32_t repeat,
                                 const rt_uint8_t key[AES_PERF_KEY_LEN],
                                 const rt_uint8_t iv[AES_PERF_IV_LEN],
                                 rt_uint64_t *enc_us,
                                 rt_uint64_t *dec_us)
{
#if defined(RT_USING_HWCRYPTO) && AES_PERF_HWCRYPTO_AVAILABLE
    struct rt_hwcrypto_ctx *ctx = RT_NULL;
    rt_uint8_t *work = RT_NULL;
    rt_uint8_t *cipher_ref = RT_NULL;
    rt_uint64_t enc_cycles = 0ULL;
    rt_uint64_t dec_cycles = 0ULL;
    rt_uint32_t i;
    rt_err_t ret = RT_EOK;

    ctx = rt_hwcrypto_symmetric_create(rt_hwcrypto_dev_default(), HWCRYPTO_TYPE_AES_CBC);
    if (ctx == RT_NULL)
    {
        return -RT_ERROR;
    }

    if (rt_hwcrypto_symmetric_setkey(ctx, key, 128) != RT_EOK)
    {
        ret = -RT_ERROR;
        goto __exit;
    }

    work = (rt_uint8_t *)rt_malloc(data_len);
    cipher_ref = (rt_uint8_t *)rt_malloc(data_len);
    if ((work == RT_NULL) || (cipher_ref == RT_NULL))
    {
        ret = -RT_ENOMEM;
        goto __exit;
    }

    for (i = 0; i < repeat; i++)
    {
        rt_uint64_t start;
        rt_uint64_t end;

        rt_memcpy(work, plain, data_len);
        rt_hwcrypto_symmetric_setiv(ctx, iv, AES_PERF_IV_LEN);

        start = read_mcycle64();
        if (rt_hwcrypto_symmetric_crypt(ctx, HWCRYPTO_MODE_ENCRYPT, data_len, work, work) != RT_EOK)
        {
            ret = -RT_ERROR;
            goto __exit;
        }
        end = read_mcycle64();
        enc_cycles += (end - start);

        if (i == 0U)
        {
            rt_memcpy(cipher_ref, work, data_len);
        }

        rt_hwcrypto_symmetric_setiv(ctx, iv, AES_PERF_IV_LEN);

        start = read_mcycle64();
        if (rt_hwcrypto_symmetric_crypt(ctx, HWCRYPTO_MODE_DECRYPT, data_len, work, work) != RT_EOK)
        {
            ret = -RT_ERROR;
            goto __exit;
        }
        end = read_mcycle64();
        dec_cycles += (end - start);

        if (rt_memcmp(work, plain, data_len) != 0)
        {
            ret = -RT_ERROR;
            goto __exit;
        }
    }

    *enc_us = cycles_to_us(enc_cycles / repeat);
    *dec_us = cycles_to_us(dec_cycles / repeat);

__exit:
    if (cipher_ref)
    {
        rt_free(cipher_ref);
    }
    if (work)
    {
        rt_free(work);
    }
    if (ctx)
    {
        rt_hwcrypto_symmetric_destroy(ctx);
    }
    return ret;
#else
    RT_UNUSED(plain);
    RT_UNUSED(data_len);
    RT_UNUSED(repeat);
    RT_UNUSED(key);
    RT_UNUSED(iv);
    RT_UNUSED(enc_us);
    RT_UNUSED(dec_us);
    return -RT_ENOSYS;
#endif
}

static rt_err_t aes_cbc_sw_bench(const rt_uint8_t *plain,
                                 rt_size_t data_len,
                                 rt_uint32_t repeat,
                                 const rt_uint8_t key[AES_PERF_KEY_LEN],
                                 const rt_uint8_t iv[AES_PERF_IV_LEN],
                                 rt_uint64_t *enc_us,
                                 rt_uint64_t *dec_us)
{
    rt_uint8_t *work = RT_NULL;
    rt_uint64_t enc_cycles = 0ULL;
    rt_uint64_t dec_cycles = 0ULL;
    rt_uint32_t i;

    if ((atbmwifi_aes_128_cbc_encrypt == RT_NULL) || (atbmwifi_aes_128_cbc_decrypt == RT_NULL))
    {
        return aes_cbc_sw_mbedtls(plain, data_len, repeat, key, iv, enc_us, dec_us);
    }

    work = (rt_uint8_t *)rt_malloc(data_len);
    if (work == RT_NULL)
    {
        return -RT_ENOMEM;
    }

    for (i = 0; i < repeat; i++)
    {
        rt_uint64_t start;
        rt_uint64_t end;

        rt_memcpy(work, plain, data_len);

        start = read_mcycle64();
        if (atbmwifi_aes_128_cbc_encrypt(key, iv, work, data_len) != 0)
        {
            rt_free(work);
            return -RT_ERROR;
        }
        end = read_mcycle64();
        enc_cycles += (end - start);

        start = read_mcycle64();
        if (atbmwifi_aes_128_cbc_decrypt(key, iv, work, data_len) != 0)
        {
            rt_free(work);
            return -RT_ERROR;
        }
        end = read_mcycle64();
        dec_cycles += (end - start);

        if (rt_memcmp(work, plain, data_len) != 0)
        {
            rt_free(work);
            return -RT_ERROR;
        }
    }

    rt_free(work);
    *enc_us = cycles_to_us(enc_cycles / repeat);
    *dec_us = cycles_to_us(dec_cycles / repeat);
    return RT_EOK;
}

static int aes_perf_test(int argc, char *argv[])
{
    rt_uint32_t repeat = AES_PERF_DEF_REPEAT;
    rt_size_t data_len = AES_PERF_DEF_DATA_LEN;
    rt_uint8_t key[AES_PERF_KEY_LEN];
    rt_uint8_t iv[AES_PERF_IV_LEN];
    rt_uint8_t *plain = RT_NULL;
    rt_uint64_t sw_enc_us = 0ULL;
    rt_uint64_t sw_dec_us = 0ULL;
    rt_uint64_t hw_enc_us = 0ULL;
    rt_uint64_t hw_dec_us = 0ULL;
    rt_err_t sw_ret;
    rt_err_t hw_ret;
    rt_uint32_t sw_mbps_x100;
    rt_uint32_t hw_mbps_x100;
    rt_uint32_t i;

    if ((argc >= 2) && !strcmp(argv[1], "help"))
    {
        rt_kprintf("Usage: aes_perf_test [repeat] [bytes]\n");
        rt_kprintf("Default: repeat=%u bytes=%u\n", AES_PERF_DEF_REPEAT, AES_PERF_DEF_DATA_LEN);
        rt_kprintf("Note: bytes must be multiple of 16 for AES-CBC.\n");
        return RT_EOK;
    }

    if (argc >= 2)
    {
        int value = atoi(argv[1]);
        if (value > 0)
        {
            repeat = (rt_uint32_t)value;
        }
    }

    if (argc >= 3)
    {
        int value = atoi(argv[2]);
        if (value > 0)
        {
            data_len = (rt_size_t)value;
        }
    }

    if ((data_len == 0U) || ((data_len & 0x0FU) != 0U))
    {
        rt_kprintf("aes_perf_test: bytes must be positive and aligned to 16.\n");
        return -RT_ERROR;
    }

    plain = (rt_uint8_t *)rt_malloc(data_len);
    if (plain == RT_NULL)
    {
        rt_kprintf("aes_perf_test: alloc plain buffer failed\n");
        return -RT_ENOMEM;
    }

    for (i = 0; i < AES_PERF_KEY_LEN; i++)
    {
        key[i] = (rt_uint8_t)i;
        iv[i] = (rt_uint8_t)(0xA0U + i);
    }

    for (i = 0; i < data_len; i++)
    {
        plain[i] = (rt_uint8_t)((i * 17U + 11U) & 0xFFU);
    }

    sw_ret = aes_cbc_sw_bench(plain, data_len, repeat, key, iv, &sw_enc_us, &sw_dec_us);
    hw_ret = aes_cbc_hw_bench(plain, data_len, repeat, key, iv, &hw_enc_us, &hw_dec_us);

    sw_mbps_x100 = throughput_x100(data_len, sw_enc_us);
    hw_mbps_x100 = throughput_x100(data_len, hw_enc_us);

    rt_kprintf("AES-128-CBC perf, data=%uB, repeat=%u\n", (unsigned)data_len, (unsigned)repeat);
    rt_kprintf("platform\t\tenc_avg(us)\tdec_avg(us)\tthroughput(MB/s)\n");

    if (sw_ret == RT_EOK)
    {
        rt_kprintf("RISC-V(software)\t%lu\t\t%lu\t\t%u.%02u\n",
                   (unsigned long)sw_enc_us,
                   (unsigned long)sw_dec_us,
                   (unsigned)(sw_mbps_x100 / 100U),
                   (unsigned)(sw_mbps_x100 % 100U));
    }
    else
    {
        rt_kprintf("RISC-V(software)\tN/A\t\tN/A\t\tN/A (software AES backend not linked)\n");
    }

    if (hw_ret == RT_EOK)
    {
        rt_kprintf("RISC-V(hw accel)\t%lu\t\t%lu\t\t%u.%02u\n",
                   (unsigned long)hw_enc_us,
                   (unsigned long)hw_dec_us,
                   (unsigned)(hw_mbps_x100 / 100U),
                   (unsigned)(hw_mbps_x100 % 100U));
    }
    else
    {
        rt_kprintf("RISC-V(hw accel)\tN/A\t\tN/A\t\tN/A (hwcrypto AES-CBC unavailable)\n");
    }

    if ((sw_ret == RT_EOK) && (hw_ret == RT_EOK) && (hw_enc_us > 0ULL))
    {
        rt_uint64_t speedup_x100 = (sw_enc_us * 100ULL) / hw_enc_us;
        rt_kprintf("speedup(enc)= %u.%02ux\n",
                   (unsigned)(speedup_x100 / 100ULL),
                   (unsigned)(speedup_x100 % 100ULL));
    }

    rt_free(plain);
    return RT_EOK;
}
MSH_CMD_EXPORT(aes_perf_test, AES-128-CBC software/hardware performance comparison);

static rt_uint32_t rotl32(rt_uint32_t value, rt_uint8_t shift)
{
    rt_uint8_t s = (rt_uint8_t)(shift & 31U);

    if (s == 0U)
    {
        return value;
    }

    return (value << s) | (value >> (32U - s));
}

static rt_uint64_t rotl64(rt_uint64_t value, rt_uint8_t shift)
{
    rt_uint8_t s = (rt_uint8_t)(shift & 63U);

    if (s == 0U)
    {
        return value;
    }

    return (value << s) | (value >> (64U - s));
}

static rt_bool_t pd_irq_pins_prepare(void)
{
    g_pd_irq_in_pin = rt_pin_get(PD_IRQ_IN_PIN_NAME);
    g_pd_irq_gen_pin = rt_pin_get(PD_IRQ_GEN_PIN_NAME);
    g_pd_irq_mirror_pin = rt_pin_get(PD_IRQ_MIRROR_PIN_NAME);

    if ((g_pd_irq_in_pin < 0) || (g_pd_irq_gen_pin < 0) || (g_pd_irq_mirror_pin < 0))
    {
        rt_kprintf("pd_irq_test: invalid pin mapping, check PD.15/PD.16/PD.17\n");
        return RT_FALSE;
    }

    return RT_TRUE;
}

static rt_uint64_t complex_math_kernel(rt_uint32_t rounds)
{
    rt_uint32_t vec[16];
    rt_uint32_t mat_a[4][4];
    rt_uint32_t mat_b[4][4];
    rt_uint32_t mat_t[4][4];
    rt_uint32_t state_a = 0x243F6A88U;
    rt_uint32_t state_b = 0x85A308D3U;
    rt_uint64_t acc = 0x13198A2E03707344ULL;
    rt_uint32_t i;
    rt_uint32_t j;
    rt_uint32_t k;
    rt_uint32_t r;

    for (i = 0; i < 16U; i++)
    {
        state_a = state_a * 1664525U + 1013904223U;
        vec[i] = state_a ^ rotl32(state_a, (rt_uint8_t)((i % 29U) + 1U)) ^ (0x9E3779B9U * (i + 1U));
    }

    for (i = 0; i < 4U; i++)
    {
        for (j = 0; j < 4U; j++)
        {
            state_b = state_b * 1103515245U + 12345U;
            mat_a[i][j] = state_b ^ vec[((i * 4U) + j) & 15U];
            mat_b[i][j] = rotl32(state_b + 0xA5A5A5A5U,
                                 (rt_uint8_t)(((i + j + 3U) & 31U)));
        }
    }

    for (r = 0; r < rounds; r++)
    {
        for (i = 0; i < 16U; i++)
        {
            rt_uint64_t v = vec[i];
            rt_uint64_t n1 = vec[(i + 1U) & 15U];
            rt_uint64_t n2 = vec[(i + 5U) & 15U];
            rt_uint64_t mix = v * v + n1 * n2 + ((v ^ n2) * 2654435761ULL);

            mix ^= ((rt_uint64_t)rotl32(state_b, (rt_uint8_t)((i + 7U) & 31U)) << 17);
            mix += ((rt_uint64_t)state_a << (i & 7U));

            vec[i] = (rt_uint32_t)(mix ^ (mix >> 23) ^ (mix >> 41));

            state_a = state_a * 22695477U + 1U + vec[i];
            state_b ^= rotl32(state_a + vec[(i + 3U) & 15U],
                              (rt_uint8_t)((i % 11U) + 5U));
            state_b += 0x9E3779B9U;
        }

        for (i = 0; i < 4U; i++)
        {
            for (j = 0; j < 4U; j++)
            {
                rt_uint64_t sum = 0;

                for (k = 0; k < 4U; k++)
                {
                    rt_uint32_t left = mat_a[i][k] + (vec[(i + k + r) & 15U] | 1U);
                    rt_uint32_t right = mat_b[k][j] ^
                                        rotl32(state_b, (rt_uint8_t)((k + j + r) & 31U));

                    sum += (rt_uint64_t)left * (rt_uint64_t)(right | 1U);
                }

                mat_t[i][j] = (rt_uint32_t)((sum >> 19) ^ sum ^ vec[((i * 4U) + j) & 15U]);
            }
        }

        for (i = 0; i < 4U; i++)
        {
            for (j = 0; j < 4U; j++)
            {
                mat_a[i][j] = mat_b[i][j] ^ vec[(i + j + r) & 15U];
                mat_b[i][j] = mat_t[i][j] +
                              rotl32(state_a,
                                     (rt_uint8_t)(((i * 4U) + j + 1U) & 31U));
            }
        }

        {
            rt_uint64_t x = acc ^ ((rt_uint64_t)state_a << 32) ^ (rt_uint64_t)state_b;
            rt_uint64_t guess;

            x ^= ((rt_uint64_t)vec[r & 15U] << 1);
            x |= 1ULL;
            guess = (x >> 1) + 1ULL;

            for (i = 0; i < 3U; i++)
            {
                guess = (guess + (x / guess)) >> 1;
            }

            acc ^= guess * 0xD6E8FEB86659FD93ULL;
            acc += ((rt_uint64_t)state_a << 17) ^ ((rt_uint64_t)state_b << 5) ^ x;
            acc = rotl64(acc, (rt_uint8_t)((r & 15U) + 3U));
        }
    }

    for (i = 0; i < 16U; i++)
    {
        acc ^= ((rt_uint64_t)vec[i] << ((i & 7U) * 8U));
    }

    for (i = 0; i < 4U; i++)
    {
        for (j = 0; j < 4U; j++)
        {
            acc ^= ((rt_uint64_t)mat_a[i][j] << ((j & 3U) * 16U));
            acc += ((rt_uint64_t)mat_b[i][j] << ((i & 3U) * 8U));
            acc = rotl64(acc, 7U);
        }
    }

    return acc ^ ((rt_uint64_t)state_a << 32) ^ state_b;
}

static void pd15_irq_handler(void *args)
{
    RT_UNUSED(args);

    g_pd17_level = (g_pd17_level == PIN_LOW) ? PIN_HIGH : PIN_LOW;
    rt_pin_write(g_pd_irq_mirror_pin, g_pd17_level);
    g_pd15_irq_count++;
}

static void pd_irq_toggle_entry(void *parameter)
{
    RT_UNUSED(parameter);

    while (g_pd_irq_test_running)
    {
        g_pd16_level = (g_pd16_level == PIN_LOW) ? PIN_HIGH : PIN_LOW;
        rt_pin_write(g_pd_irq_gen_pin, g_pd16_level);

        if (g_toggle_half_period_us > 0)
        {
            rt_hw_us_delay(g_toggle_half_period_us);
        }
    }

    rt_pin_write(g_pd_irq_gen_pin, PIN_LOW);
    g_pd16_level = PIN_LOW;
    g_pd_irq_thread = RT_NULL;
}

static void pd_irq_test_stop_internal(void)
{
    g_pd_irq_test_running = RT_FALSE;

    if (g_pd_irq_thread != RT_NULL)
    {
        rt_thread_mdelay(2);
    }

    rt_pin_irq_enable(g_pd_irq_in_pin, PIN_IRQ_DISABLE);
    rt_pin_detach_irq(g_pd_irq_in_pin);

    rt_pin_write(g_pd_irq_gen_pin, PIN_LOW);
    rt_pin_write(g_pd_irq_mirror_pin, PIN_LOW);
    g_pd16_level = PIN_LOW;
    g_pd17_level = PIN_LOW;
}

static rt_err_t pd_irq_test_start(rt_uint32_t half_period_us)
{
    rt_err_t ret;

    if (!pd_irq_pins_prepare())
    {
        return -RT_EINVAL;
    }

    rt_pin_mode(g_pd_irq_in_pin, PIN_MODE_INPUT);
    rt_pin_mode(g_pd_irq_gen_pin, PIN_MODE_OUTPUT);
    rt_pin_mode(g_pd_irq_mirror_pin, PIN_MODE_OUTPUT);
    rt_pin_write(g_pd_irq_gen_pin, PIN_LOW);
    rt_pin_write(g_pd_irq_mirror_pin, PIN_LOW);

    g_pd16_level = PIN_LOW;
    g_pd17_level = PIN_LOW;
    g_pd15_irq_count = 0;
    g_toggle_half_period_us = half_period_us;

    ret = rt_pin_attach_irq(g_pd_irq_in_pin,
                            PIN_IRQ_MODE_RISING_FALLING,
                            pd15_irq_handler,
                            RT_NULL);
    if (ret != RT_EOK)
    {
        rt_kprintf("pd_irq_test: attach irq failed: %d\n", ret);
        return ret;
    }

    ret = rt_pin_irq_enable(g_pd_irq_in_pin, PIN_IRQ_ENABLE);
    if (ret != RT_EOK)
    {
        rt_pin_detach_irq(g_pd_irq_in_pin);
        rt_kprintf("pd_irq_test: enable irq failed: %d\n", ret);
        return ret;
    }

    g_pd_irq_test_running = RT_TRUE;
    g_pd_irq_thread = rt_thread_create("pdirq",
                                       pd_irq_toggle_entry,
                                       RT_NULL,
                                       1024,
                                       18,
                                       5);
    if (g_pd_irq_thread == RT_NULL)
    {
        g_pd_irq_test_running = RT_FALSE;
        rt_pin_irq_enable(g_pd_irq_in_pin, PIN_IRQ_DISABLE);
        rt_pin_detach_irq(g_pd_irq_in_pin);
        rt_kprintf("pd_irq_test: create thread failed\n");
        return -RT_ENOMEM;
    }

    rt_thread_startup(g_pd_irq_thread);
    return RT_EOK;
}

static int pd_irq_test(int argc, char *argv[])
{
    if (argc < 2)
    {
        rt_kprintf("Usage:\n");
        rt_kprintf("  pd_irq_test start [half_period_us]\n");
        rt_kprintf("  pd_irq_test stop\n");
        rt_kprintf("  pd_irq_test status\n");
        rt_kprintf("Note: short PD.16 to PD.15 and probe PD.15+PD.17 with logic analyzer.\n");
        return -RT_ERROR;
    }

    if (!strcmp(argv[1], "start"))
    {
        rt_uint32_t half_period_us = 100;

        if (argc >= 3)
        {
            int value = atoi(argv[2]);
            if (value >= 0)
            {
                half_period_us = (rt_uint32_t)value;
            }
        }

        if (g_pd_irq_test_running)
        {
            rt_kprintf("pd_irq_test: already running\n");
            return RT_EOK;
        }

        if (pd_irq_test_start(half_period_us) != RT_EOK)
        {
            return -RT_ERROR;
        }

        rt_kprintf("pd_irq_test: started, half_period_us=%u\n", half_period_us);
        rt_kprintf("pd_irq_test: connect PD.16->PD.15, capture PD.15 and PD.17.\n");
        return RT_EOK;
    }

    if (!strcmp(argv[1], "stop"))
    {
        if (!g_pd_irq_test_running)
        {
            rt_kprintf("pd_irq_test: not running\n");
            return RT_EOK;
        }

        pd_irq_test_stop_internal();
        rt_kprintf("pd_irq_test: stopped, irq_count=%lu\n", (unsigned long)g_pd15_irq_count);
        return RT_EOK;
    }

    if (!strcmp(argv[1], "status"))
    {
        rt_kprintf("pd_irq_test: %s, half_period_us=%u, irq_count=%lu, pd16=%d, pd17=%d\n",
                   g_pd_irq_test_running ? "running" : "stopped",
                   g_toggle_half_period_us,
                   (unsigned long)g_pd15_irq_count,
                   g_pd16_level,
                   g_pd17_level);
        return RT_EOK;
    }

    rt_kprintf("pd_irq_test: unknown command: %s\n", argv[1]);
    return -RT_ERROR;
}
MSH_CMD_EXPORT(pd_irq_test, test PD.15 interrupt latency by mirroring IRQ edge on PD.17);

static int cpu_math_bench(int argc, char *argv[])
{
    rt_uint32_t rounds = 200U;
    rt_uint32_t repeat = 20U;
    rt_tick_t start_tick;
    rt_tick_t elapsed_tick;
    rt_uint32_t elapsed_ms;
    rt_uint64_t checksum = 0ULL;
    rt_uint32_t i;

    if (argc >= 2)
    {
        if (!strcmp(argv[1], "help"))
        {
            rt_kprintf("Usage: cpu_math_bench [rounds] [repeat]\n");
            rt_kprintf("Example: cpu_math_bench 300 30\n");
            return RT_EOK;
        }

        {
            int value = atoi(argv[1]);
            if (value <= 0)
            {
                rt_kprintf("cpu_math_bench: rounds must be > 0\n");
                return -RT_ERROR;
            }
            rounds = (rt_uint32_t)value;
        }
    }

    if (argc >= 3)
    {
        int value = atoi(argv[2]);
        if (value <= 0)
        {
            rt_kprintf("cpu_math_bench: repeat must be > 0\n");
            return -RT_ERROR;
        }
        repeat = (rt_uint32_t)value;
    }

    if (g_pd_irq_test_running)
    {
        rt_kprintf("cpu_math_bench: stop pd_irq_test before benchmarking\n");
        return -RT_EBUSY;
    }

    if (!pd_irq_pins_prepare())
    {
        return -RT_EINVAL;
    }

    rt_pin_mode(g_pd_irq_mirror_pin, PIN_MODE_OUTPUT);

    /* Warm up once to reduce first-run disturbance; not included in timing window. */
    g_math_bench_sink ^= complex_math_kernel(8U);

    rt_pin_write(g_pd_irq_mirror_pin, PIN_HIGH);

    start_tick = rt_tick_get();
    for (i = 0; i < repeat; i++)
    {
        checksum ^= complex_math_kernel(rounds + (i & 7U));
        checksum = rotl64(checksum, 9U) ^ (0x9E3779B97F4A7C15ULL + i);
    }
    elapsed_tick = rt_tick_get() - start_tick;

    rt_pin_write(g_pd_irq_mirror_pin, PIN_LOW);

    g_math_bench_sink = checksum;
    elapsed_ms = (rt_uint32_t)(((rt_uint64_t)elapsed_tick * 1000ULL) / RT_TICK_PER_SECOND);

    rt_kprintf("cpu_math_bench: rounds=%u repeat=%u ticks=%lu ms=%u sink=0x%08lx%08lx\n",
               rounds,
               repeat,
               (unsigned long)elapsed_tick,
               elapsed_ms,
               (unsigned long)(checksum >> 32),
               (unsigned long)(checksum & 0xFFFFFFFFULL));

    return RT_EOK;
}
MSH_CMD_EXPORT(cpu_math_bench, complex CPU math benchmark with PD.17 timing window);
#endif

int main(void)
{
#ifdef ULOG_USING_FILTER
    ulog_global_filter_lvl_set(ULOG_OUTPUT_LVL);
#endif
#ifdef RT_USING_FINSH
    pmp_trap_hook_install();
#endif
    app_localdata_init();

    app_mqtt_init();
    app_turmass_init();
    while (1)
    {
        rt_thread_mdelay(100);
    }
    
    return 0;
}

// kernel\rt-thread\src\components.c