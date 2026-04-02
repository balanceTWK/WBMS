/**
 * @file         tk8610_msu1.h
 * @brief        Device Peripheral Access Layer Header File.
 * @version      v0.1
 * @author       ping.li (ping.li@taolink-tech.com)
 * @date         2021-11-09
 *
 * @copyright Copyright (c) 2021 Shanghai Taolink Technologies Co., Ltd
 *
 * Change Logs:
 * Date           Author          Notes
 * 2021-11-09     ping.li         first implementation
 */


#ifndef __TK8610_MSU1_H__
#define __TK8610_MSU1_H__

#ifdef __cplusplus
 extern "C" {
#endif /* __cplusplus */

/**
 * @brief TK8610 Interrupt Number Definition.
 *
 */
typedef enum
{
/* =======================================  Nuclei Core Specific Interrupt Numbers  ======================================== */

    Reserved0_IRQn            =   0,              /*!<  Internal reserved */
    Reserved1_IRQn            =   1,              /*!<  Internal reserved */
    Reserved2_IRQn            =   2,              /*!<  Internal reserved */
    SysTimerSW_IRQn           =   3,              /*!<  System Timer SW interrupt */
    Reserved3_IRQn            =   4,              /*!<  Internal reserved */
    Reserved4_IRQn            =   5,              /*!<  Internal reserved */
    Reserved5_IRQn            =   6,              /*!<  Internal reserved */
    SysTimer_IRQn             =   7,              /*!<  System Timer Interrupt */
    Reserved6_IRQn            =   8,              /*!<  Internal reserved */
    Reserved7_IRQn            =   9,              /*!<  Internal reserved */
    Reserved8_IRQn            =  10,              /*!<  Internal reserved */
    Reserved9_IRQn            =  11,              /*!<  Internal reserved */
    Reserved10_IRQn           =  12,              /*!<  Internal reserved */
    Reserved11_IRQn           =  13,              /*!<  Internal reserved */
    Reserved12_IRQn           =  14,              /*!<  Internal reserved */
    Reserved13_IRQn           =  15,              /*!<  Internal reserved */
    Reserved14_IRQn           =  16,              /*!<  Internal reserved */
    BusError_IRQn             =  17,              /*!<  Bus Error interrupt */
    PerfMon_IRQn              =  18,              /*!<  Performance Monitor */
/******  TK8610 specific Interrupt Numbers **********************************************************************/
    WDT_IRQn                  =  19,      /* Watchdog Timer Interrupt */
    TIMER0_IRQn               =  20,
    TIMER1_IRQn               =  21,
    TIMER2_IRQn               =  22,
    TIMER3_IRQn               =  23,
    DMAC_IRQn                 =  24,
    PTC0_IRQn                 =  25,
    PTC1_IRQn                 =  26,
    PTC2_IRQn                 =  27,
    PTC3_IRQn                 =  28,
    UART0_IRQn                =  29,
    UART1_IRQn                =  30,
    UART2_IRQn                =  31,
    SPI0_IRQn                 =  32,
    SPI1_IRQn                 =  33,
    UART_WAKEUP_IRQn          =  34,
    QSPI_IRQn                 =  35,
    I2C0_IRQn                 =  36,
    I2C1_IRQn                 =  37,
    RTC_IRQn                  =  38,
    GPIO_IRQn                 =  39,
    EXTI0_IRQn                =  40,
    EXTI1_IRQn                =  41,
    EXTI2_IRQn                =  42,
    EXTI3_IRQn                =  43,
    EXTI4_IRQn                =  44,
    EXTI5_IRQn                =  45,
    EXTI6_IRQn                =  46,
    EXTI7_IRQn                =  47,
    AES_IRQn                  =  48,
    IPC_IRQn                  =  50,
    SOC_INT_MAX,
} IRQn_Type;

/* =========================================================================================================================== */
/* ================                                  Exception Code Definition                                ================ */
/* =========================================================================================================================== */

typedef enum EXCn {
/* =======================================  Nuclei N/NX Specific Exception Code  ======================================== */
    InsUnalign_EXCn          =   0,              /*!<  Instruction address misaligned */
    InsAccFault_EXCn         =   1,              /*!<  Instruction access fault */
    IlleIns_EXCn             =   2,              /*!<  Illegal instruction */
    Break_EXCn               =   3,              /*!<  Beakpoint */
    LdAddrUnalign_EXCn       =   4,              /*!<  Load address misaligned */
    LdFault_EXCn             =   5,              /*!<  Load access fault */
    StAddrUnalign_EXCn       =   6,              /*!<  Store or AMO address misaligned */
    StAccessFault_EXCn       =   7,              /*!<  Store or AMO access fault */
    UmodeEcall_EXCn          =   8,              /*!<  Environment call from User mode */
    MmodeEcall_EXCn          =  11,              /*!<  Environment call from Machine mode */
    NMI_EXCn                 = 0xfff,            /*!<  NMI interrupt*/
} EXCn_Type;

/**
 * @brief Configuration of the Processor and Core Peripherals
 */

/* ToDo: set the defines according your Device */
/* ToDo: define the correct core revision */
#define __NUCLEI_N_REV            0x0100    /*!< Core Revision r1p0 */

/* ToDo: define the correct core features for the nuclei_soc */
#define __ECLIC_PRESENT           1                     /*!< Set to 1 if ECLIC is present */
#define __ECLIC_BASEADDR          0xD2000000UL          /*!< Set to ECLIC baseaddr of your device */

#define __ECLIC_INTCTLBITS        4                     /*!< Set to 1 - 8, the number of hardware bits are actually implemented in the clicintctl registers. */
#define __ECLIC_INTNUM            86                    /*!< Set to 1 - 1005, the external interrupt number of ECLIC Unit */
#define __SYSTIMER_PRESENT        1                     /*!< Set to 1 if System Timer is present */
#define __SYSTIMER_BASEADDR       0xD1000000UL          /*!< Set to SysTimer baseaddr of your device */

/*!< Set to 0, 1, or 2, 0 not present, 1 single floating point unit present, 2 double floating point unit present */
#define __FPU_PRESENT             0

#define __DSP_PRESENT             0                     /*!< Set to 1 if DSP is present */
#define __PMP_PRESENT             1                     /*!< Set to 1 if PMP is present */
#define __PMP_ENTRY_NUM           8                     /*!< Set to 8 or 16, the number of PMP entries */
#define __ICACHE_PRESENT          0                     /*!< Set to 1 if I-Cache is present */
#define __DCACHE_PRESENT          0                     /*!< Set to 1 if D-Cache is present */
#define __Vendor_SysTickConfig    0                     /*!< Set to 1 if different SysTick Config is used */
#define __Vendor_EXCEPTION        0                     /*!< Set to 1 if vendor exception hander is present */
/**
  * @}
  */

#include <nmsis_core.h>                         /*!< Nuclei N/NX class processor and core peripherals */

#include "system_tk8610_msu1.h"

/** @addtogroup Exported_macro
  * @{
  */
#define BIT(a)      (1<<(a))

#define SET_BIT(REG, BIT)     ((REG) |= (BIT))

#define CLEAR_BIT(REG, BIT)   ((REG) &= ~(BIT))

#define READ_BIT(REG, BIT)    ((REG) & (BIT))

#define CLEAR_REG(REG)        ((REG) = (0x0))

#define WRITE_REG(REG, VAL)   ((REG) = (VAL))

#define READ_REG(REG)         ((REG))

#define MODIFY_REG(REG, CLEARMASK, SETMASK)  WRITE_REG((REG), (((READ_REG(REG)) & (~(CLEARMASK))) | (SETMASK)))

#define POSITION_VAL(VAL)     (__CLZ(__RBIT(VAL)))

/** @addtogroup Peripheral_registers_structures
  * @{
  */

/**
  * @brief AES
  */

typedef struct {
    __O  uint32_t AES_CR;        /**< @brief (Aes Offset: 0x00) Control Register */
    __IO uint32_t AES_MR;        /**< @brief (Aes Offset: 0x04) Mode Register */
    __I  uint32_t Reserved1[2];
    __O  uint32_t AES_IER;       /**< @brief (Aes Offset: 0x10) Interrupt Enable Register */
    __O  uint32_t AES_IDR;       /**< @brief (Aes Offset: 0x14) Interrupt Disable Register */
    __I  uint32_t AES_IMR;       /**< @brief (Aes Offset: 0x18) Interrupt Mask Register */
    __I  uint32_t AES_ISR;       /**< @brief (Aes Offset: 0x1C) Interrupt Status Register */
    __O  uint32_t AES_KEYWR[8];  /**< @brief (Aes Offset: 0x20) Key Word Register */
    __O  uint32_t AES_IDATAR[4]; /**< @brief (Aes Offset: 0x40) Input Data Register */
    __I  uint32_t AES_ODATAR[4]; /**< @brief (Aes Offset: 0x50) Output Data Register */
    __O  uint32_t AES_IVR[4];    /**< @brief (Aes Offset: 0x60) Initialization Vector Register */
    __IO uint32_t AES_AADLENR;   /**< @brief (Aes Offset: 0x70) Additional Authenticated Data Length Register */
    __IO uint32_t AES_CLENR;     /**< @brief (Aes Offset: 0x74) Plaintext/Ciphertext Length Register */
    __IO uint32_t AES_GHASHR[4]; /**< @brief (Aes Offset: 0x78) GCM Intermediate Hash Word Register */
    __I  uint32_t AES_TAGR[4];   /**< @brief (Aes Offset: 0x88) GCM Authentication Tag Word Register */
    __I  uint32_t AES_CTRR;      /**< @brief (Aes Offset: 0x98) GCM Encryption Counter Value Register */
    __IO uint32_t AES_GCMHR[4];  /**< @brief (Aes Offset: 0x9C) GCM H World Register */
    __I  uint32_t Reserved2[21];
    __IO uint32_t AES_RPR;       /**< @brief (Aes Offset: 0x100) Receive Pointer Register */
    __IO uint32_t AES_RCR;       /**< @brief (Aes Offset: 0x104) Receive Counter Register */
    __IO uint32_t AES_TPR;       /**< @brief (Aes Offset: 0x108) Transmit Pointer Register */
    __IO uint32_t AES_TCR;       /**< @brief (Aes Offset: 0x10C) Transmit Counter Register */
    __IO uint32_t AES_RNPR;      /**< @brief (Aes Offset: 0x110) Receive Next Pointer Register */
    __IO uint32_t AES_RNCR;      /**< @brief (Aes Offset: 0x114) Receive Next Counter Register */
    __IO uint32_t AES_TNPR;      /**< @brief (Aes Offset: 0x118) Transmit Next Pointer Register */
    __IO uint32_t AES_TNCR;      /**< @brief (Aes Offset: 0x11C) Transmit Next Counter Register */
    __O  uint32_t AES_PTCR;      /**< @brief (Aes Offset: 0x120) Transfer Control Register */
    __I  uint32_t AES_PTSR;      /**< @brief (Aes Offset: 0x124) Transfer Status Register */
} AES_TypeDef;

/**
  * @brief DMA
  */
#define DMA_CHANNEL_NUM     2

typedef struct
{
    __IO uint32_t CHSRCADDR;                    /*!< DMAC Channel source address registers                Address offset: 0x00 */
    __IO uint32_t CHDESTADDR;                   /*!< DMAC Channel destination address registers           Address offset: 0x04 */
    __IO uint32_t CHLLI;                        /*!< DMAC Channel linked list item register               Address offset: 0x08*/
    __IO uint32_t CHCONTROL;                    /*!< DMAC Channel control registers                       Address offset: 0x0C*/
    __IO uint32_t CHCONFIG;                     /*!< DMAC Channel configuration registers                 Address offset: 0x10*/
    uint32_t Reserved[3];
} DMA_CH_TypeDef;

typedef struct
{
    __IO uint32_t INTST;                        /*!< DMAC Interrupt status register                         Address offset: 0x00 */
    __IO uint32_t INTTCST;                      /*!< DMAC Interrupt terminal count status register          Address offset: 0x04 */
    __IO uint32_t INTTCCLEAR;                   /*!< DMAC Interrupt terminal count clear register           Address offset: 0x08 */
    __IO uint32_t INTERRST;                     /*!< DMAC Interrupt error status register                   Address offset: 0x0C */
    __IO uint32_t INTERRCLR;                    /*!< DMAC Interrupt error clear register                    Address offset: 0x10 */
    __IO uint32_t RAWINTTCST;                   /*!< DMAC Raw interrupt terminal count status register      Address offset: 0x14 */
    __IO uint32_t RAWINTERRST;                  /*!< DMAC Raw error interrupt status register               Address offset: 0x18 */
    __IO uint32_t ENBLDCHNS;                    /*!< DMAC Enabled channel register                          Address offset: 0x1C */
    __IO uint32_t SOFTBREQ;                     /*!< DMAC Software burst request register                   Address offset: 0x20 */
    __IO uint32_t SOFTSREQ;                     /*!< DMAC Software single request register                  Address offset: 0x24 */
    __IO uint32_t SOFTLBREQ;                    /*!< DMAC Software last burst request register              Address offset: 0x28 */
    __IO uint32_t SOFTLSREQ;                    /*!< DMAC Software last single request register             Address offset: 0x2C */
    __IO uint32_t CONFIG;                       /*!< DMAC Configuration register                            Address offset: 0x30 */
    __IO uint32_t SYNC;                         /*!< DMAC Synchronization register                          Address offset: 0x34 */
    uint32_t Reserved[50];
    DMA_CH_TypeDef CHCONFIG[DMA_CHANNEL_NUM];
} DMA_TypeDef;

/**
  * @brief EXTI
  */
#define EXTI_CHANNEL_NUM     8

typedef struct
{
    uint32_t      RESERVED[0xc0>>2];                    /*!< Reserved */
    __IO uint32_t CTRL;                                 /*!< EXTI control register,                             Address offset: 0xC4 */
    __IO uint32_t STATUS;                               /*!< EXTI status register,                              Address offset: 0xC8 */
    __IO uint32_t CNT[EXTI_CHANNEL_NUM];                /*!< EXTI count register,                               Address offset: 0xCC */
    __IO uint32_t RAW;                                  /*!< EXTI raw status register,                          Address offset: 0xEC */
} EXTI_TypeDef;

/**
  * @brief GPIO
  */

typedef struct
{
    uint32_t      RESERVED0[255];   /*!< Reserved */
    __IO uint32_t DATA;             /*!< GPIO data register,                              Address offset: 0x3FC */
    __IO uint32_t DIR;              /*!< GPIO direction register,                         Address offset: 0x400 */
    __IO uint32_t IS;               /*!< GPIO interrupt sense register,                   Address offset: 0x404 */
    __IO uint32_t IBE;              /*!< GPIO interrupt both edges register,              Address offset: 0x408 */
    __IO uint32_t IEV;              /*!< GPIO interrupt event register,                   Address offset: 0x40C */
    __IO uint32_t IE;               /*!< GPIO interrupt mask register,                    Address offset: 0x410 */
    __IO uint32_t RIS;              /*!< GPIO raw interrupt status register,              Address offset: 0x414 */
    __IO uint32_t MIS;              /*!< GPIO mask interrupt status register,             Address offset: 0x418 */
    __IO uint32_t IC;               /*!< GPIO interrupt clear register,                   Address offset: 0x41C */
    __IO uint32_t AFSEL;            /*!< GPIO mode control select register,               Address offset: 0x420 */
} GPIO_TypeDef;

/**
  * @brief I2C
  */

typedef struct
{
    __IO uint32_t I2C_PRERLO;       /*!< I2C Clock Prescale register lo-byte,                           Address offset: 0x00 */
    __IO uint32_t I2C_PRERHI;       /*!< I2C Clock Prescale register hi-byte,                           Address offset: 0x04 */
    __IO uint32_t I2C_CTR;          /*!< I2C Control register,                                          Address offset: 0x08 */
    __IO uint32_t I2C_TXR_RXR;      /*!< I2C Transmit Receive register,                                 Address offset: 0x0C */
    __IO uint32_t I2C_CR_SR;        /*!< I2C Command Status register,                                   Address offset: 0x10 */
} I2C_TypeDef;

/**
  * @brief PWM
  */

typedef struct
{
    __IO uint32_t CNTR;       /*!< PWM counter register,                      Address offset: 0x00 */
    __IO uint32_t HRC;        /*!< PWM HI Reference/Capture register,         Address offset: 0x04 */
    __IO uint32_t LRC;        /*!< PWM LO Reference/Capture register,         Address offset: 0x08 */
    __IO uint32_t CTRL;       /*!< PWM Control register,                      Address offset: 0x0C */
} PWM_TypeDef;

/**
  * @brief QSPI
  */

typedef struct
{
    __IO uint32_t CNTR;       /*!< PTC counter register,                      Address offset: 0x00 */
    __IO uint32_t HRC;        /*!< PTC HI Reference/Capture register,         Address offset: 0x04 */
    __IO uint32_t LRC;        /*!< PTC LO Reference/Capture register,         Address offset: 0x08 */
    __IO uint32_t CTRL;       /*!< PTC Control register,                      Address offset: 0x0C */
} QSPI_TypeDef;

/**
  * @brief RTC
  */

typedef struct
{
    __IO uint32_t CNTR;     /*!< RTC counter register,                                      Address offset: 0x00 */
    __IO uint32_t MATCH;    /*!< RTC match register,                                        Address offset: 0x04 */
    __IO uint32_t LOAD;     /*!< RTC load register,                                         Address offset: 0x08 */
    __IO uint32_t CTRL;     /*!< RTC control register,                                      Address offset: 0x0C */
    __IO uint32_t IMSC;     /*!< RTC interrupt mask set and clear register,                 Address offset: 0x10 */
    __IO uint32_t RIS;      /*!< RTC raw interrupt status register,                         Address offset: 0x14 */
    __IO uint32_t MIS;      /*!< RTC mask interrupt status register,                        Address offset: 0x18 */
    __IO uint32_t ICR;      /*!< RTC interrupt clear register,                              Address offset: 0x1C */
} RTC_TypeDef;

/**
  * @brief SPI
  */

typedef struct
{
    __IO uint32_t CR0;                /*!< SPI Control register 0,                      Address offset: 0x00 */
    __IO uint32_t CR1;                /*!< SPI Control register 1,                      Address offset: 0x04 */
    __IO uint32_t DR;                 /*!< SPI Data register,                           Address offset: 0x08 */
    __IO uint32_t SR;                 /*!< SPI Status register,                         Address offset: 0x0C */
    __IO uint32_t CPSR;               /*!< SPI Clock Pre-Scale register,                Address offset: 0x10 */
    __IO uint32_t IMSC;               /*!< SPI Interrupt Mask Set/Clear register,       Address offset: 0x14 */
    __IO uint32_t RIS;                /*!< SPI Interrupt Raw Int. Status register,      Address offset: 0x18 */
    __IO uint32_t MIS;                /*!< SPI Interrupt Masked Int. Status register,   Address offset: 0x1C */
    __IO uint32_t ICR;                /*!< SPI Interrupt Clear register,                Address offset: 0x20 */
    __IO uint32_t DMACR;              /*!< SPI DMA Control register,                    Address offset: 0x24 */
    uint32_t      RESERVED0[23];      /*!< Reserved */
    __IO uint32_t TCR;                /*!< SPI Test Control register,                   Address offset: 0x80 */
    __IO uint32_t ITIP;               /*!< SPI Integration Test InPut register,         Address offset: 0x84 */
    __IO uint32_t ITOP;               /*!< SPI Integration Test OutPut register,        Address offset: 0x88 */
    __IO uint32_t TDR;                /*!< SPI Integration Test Data register,          Address offset: 0x8C */
} SPI_TypeDef;

/**
  * @brief SYSCTRL
  */

typedef struct
{
    __IO uint32_t GPIOPULL;       /*!< GPIO pull-up enable register,                          Address offset: 0x00 */
    __IO uint32_t GPIOIE;         /*!< GPIO input enable control register,                    Address offset: 0x04 */
    __IO uint32_t HPMUX;          /*!< GPIO high PIN MUX register,                            Address offset: 0x08 */
    __IO uint32_t GPIOIM;         /*!< GPIO interrupt mask register,                          Address offset: 0x0C */
    __IO uint32_t GPIOIS;         /*!< GPIO interrupt status register,                        Address offset: 0x10 */
    __IO uint32_t PMUXA;          /*!< GPIO A PIN MUX register,                               Address offset: 0x14 */
    __IO uint32_t PMUXB;          /*!< GPIO B PIN MUX register,                               Address offset: 0x18 */
    __IO uint32_t CLKCFG;         /*!< Clock Config register,                                 Address offset: 0x1C */
    __IO uint32_t CLKDIV0;        /*!< Clock Divider 0 register,                              Address offset: 0x20 */
    __IO uint32_t CLKDIV1;        /*!< Clock Divider 1 register,                              Address offset: 0x24 */
    __IO uint32_t CLKDIV2;        /*!< Clock Divider 2 register,                              Address offset: 0x28 */
    __IO uint32_t CLKDIV3;        /*!< Clock Divider 3 register,                              Address offset: 0x2C */
    __IO uint32_t CLKDIV4;        /*!< Clock Divider 4 register,                              Address offset: 0x30 */
       uint32_t Reserved2;
    __IO uint32_t PWRMGT;         /*!< Power Management register,                             Address offset: 0x38 */
    __IO uint32_t RSTCTRLA;       /*!< Reset Control A register,                              Address offset: 0x3C */
    __IO uint32_t RSTCTRLB;       /*!< Reset Control B register,                              Address offset: 0x40 */
    __IO uint32_t CFG0;           /*!< Mode Config 0 register,                                Address offset: 0x44 */
    __IO uint32_t CFG1;           /*!< Mode Config 1 register,                                Address offset: 0x48 */
    __IO uint32_t PLLCTRL;        /*!< PLL Control register,                                  Address offset: 0x4C */
    __IO uint32_t IPCGEN;         /*!< IPC Signal Generate register,                          Address offset: 0x50 */
    __IO uint32_t IPCCLEAR;       /*!< IPC Signal Clear register,                             Address offset: 0x54 */
       uint32_t Reserved3[10];
    __IO uint32_t RTCDAT;         /*!< RTC Data register,                                     Address offset: 0x80 */
    __IO uint32_t RTCCTRL;        /*!< RTC Control register,                                  Address offset: 0x84 */
} SYSCTRL_TypeDef;

/**
  * @brief TIMER
  */

typedef struct
{
    __IO uint32_t LOAD;       /*!< TIMER load value register,                         Address offset: 0x00 */
    __IO uint32_t VALUE;      /*!< TIMER current value register,                      Address offset: 0x04 */
    __IO uint32_t CONTROL;    /*!< TIMER control register,                            Address offset: 0x08 */
    __IO uint32_t INTCLR;     /*!< TIMER interrupt clear register,                    Address offset: 0x0C */
    __IO uint32_t RIS;        /*!< TIMER raw interrupt status register,               Address offset: 0x10 */
    __IO uint32_t MIS;        /*!< TIMER masked interrupt status register,            Address offset: 0x14 */
    __IO uint32_t BGLOAD;     /*!< TIMER Background load value register,              Address offset: 0x18 */
} TIMER_TypeDef;

/**
  * @brief WDT
  */

typedef struct
{
    __IO uint32_t LOAD;     /*!< Watchdog load register,                                Address offset: 0x00 */
    __IO uint32_t VALUE;    /*!< Watchdog current value register,                       Address offset: 0x04 */
    __IO uint32_t CR;       /*!< Watchdog control register,                             Address offset: 0x08 */
    __IO uint32_t INTCLR;   /*!< Watchdog interrupt clear register,                     Address offset: 0x0C */
    __IO uint32_t LOCK;     /*!< Watchdog lock register,                                Address offset: 0x10 */
    __IO uint32_t MIS;      /*!< Watchdog Masked Interrupt Status register,             Address offset: 0x14 */
} WDT_TypeDef;

/**
  * @brief UART
  */

typedef struct
{
    __IO uint32_t DATA;       /*!< UART0 Data(Divisor Latch LSB) register,              Address offset: 0x00 */
    __IO uint32_t RSR_ECR;    /*!< UART0 Interrupt Enable(Divisor Latch MSB) register,  Address offset: 0x04 */
    uint32_t Reserved1[4];
    __IO uint32_t FR;         /*!< UART0 Flag register,                                 Address offset: 0x18 */
    uint32_t Reserved2;
    __IO uint32_t LPR;        /*!< UART0 Low Power Count register,                      Address offset: 0x20 */
    __IO uint32_t IBRD;       /*!< UART0 Integer Baud Rate Divisor register,            Address offset: 0x24 */
    __IO uint32_t FBRD;       /*!< UART0 Fractional Baud Rate Divisor register,         Address offset: 0x28 */
    __IO uint32_t LCR;        /*!< UART0 Line Control register,                         Address offset: 0x2C */
    __IO uint32_t CR;         /*!< UART0 Control register,                              Address offset: 0x30 */
    __IO uint32_t IFLS;       /*!< UART0 Interrupt Fifo Level register,                 Address offset: 0x34 */
    __IO uint32_t IMSC;       /*!< UART0 Interrupt Mask Set/Clear register,             Address offset: 0x38 */
    __IO uint32_t RIS;        /*!< UART0 Raw Interrupt Status register,                 Address offset: 0x3C */
    __IO uint32_t MIS;        /*!< UART0 Masked Interrupt Status register,              Address offset: 0x40 */
    __IO uint32_t ICR;        /*!< UART0 Interrupt Clear Status register,               Address offset: 0x44 */
    __IO uint32_t DMACR;      /*!< UART0 DMA Control register,                          Address offset: 0x48 */
} UART_TypeDef;

/**
  * @brief UART1
  */

typedef struct
{
    __IO uint32_t DATA_DLL; /*!< UART1 Data(Divisor Latch LSB) register,                Address offset: 0x00 */
    __IO uint32_t IER_DLM;  /*!< UART1 Interrupt Enable(Divisor Latch MSB) register,    Address offset: 0x04 */
    __IO uint32_t IIR_FCR;  /*!< UART1 Interrupt Identification FIFO Control register,  Address offset: 0x08 */
    __IO uint32_t LCR;      /*!< UART1 Line Control register,                           Address offset: 0x0C */
    __IO uint32_t MCR;      /*!< UART1 Modem Control register,                          Address offset: 0x10 */
    __IO uint32_t LSR;      /*!< UART1 Line Status register,                            Address offset: 0x14 */
    __IO uint32_t MSR;      /*!< UART1 Modem Status register,                           Address offset: 0x18 */
    __IO uint32_t SCR;      /*!< UART1 Scratch register,                                Address offset: 0x1C */
} UART1_TypeDef;

/**
  * @}
  */


/** @addtogroup Peripheral_memory_map
  * @{
  */
#define BOOT_ROM_BASE          0x00000000U /*!< Base address of : CPU Code ROM(8KB)                                                     */
#define OCRAM0_REMAP_BASE      0x00000000U /*!< Base address of : CPU Code RAM(64KB)                                                    */
#define BOOT_ROM_MIRROR        0x01000000U /*!< Base address of : MIRROR CPU Code ROM(8KB)                                              */
#define OCRAM0_DRAM1_BASE      0x20000000U /*!< Base address of : CPU Data RAM(64KB)                                                    */
#define OCRAM0_DRAM2_BASE      0x80000000U /*!< Base address of : CPU Data RAM(64KB)                                                    */
#define PERIPH_BASE            0xC0000000U /*!< Base address of : AHB/ABP Peripherals                                                   */
#define TUBE_BASE              0x60000000U /*!< Base address of : TUBE                                                                  */

/*!< Peripheral memory map */
#define AHBPERIPH_BASE        PERIPH_BASE
#define APB0PERIPH_BASE       (PERIPH_BASE + 0x02000000U)
#define APB1PERIPH_BASE       (PERIPH_BASE + 0x03000000U)

/*!< AHB peripherals */
#define DMA_BASE              (AHBPERIPH_BASE + 0x01000000U)

/*!< APB0 peripherals */
#define QSPI_DAC_BASE         (APB0PERIPH_BASE + 0x00000U)

/*!< APB1 peripherals */
#define TIMER_BASE            (APB1PERIPH_BASE + 0x00000U)
#define RTC_BASE              (APB1PERIPH_BASE + 0x10000U)
#define WDT_BASE              (APB1PERIPH_BASE + 0x20000U)
#define GPIO_BASE             (APB1PERIPH_BASE + 0x30000U)
#define PWM_BASE              (APB1PERIPH_BASE + 0x40000U)
#define SYSCTRL_BASE          (APB1PERIPH_BASE + 0x50000U)
#define EXTI_BASE             (APB1PERIPH_BASE + 0x60000U)
#define SPI0_BASE             (APB1PERIPH_BASE + 0x70000U)
#define SPI1_BASE             (APB1PERIPH_BASE + 0x80000U)
#define AES_BASE              (APB1PERIPH_BASE + 0x90000U)
#define UART0_BASE            (APB1PERIPH_BASE + 0xa0000U)
#define UART1_BASE            (APB1PERIPH_BASE + 0xb0000U)
#define UART2_BASE            (APB1PERIPH_BASE + 0xc0000U)
#define I2C0_BASE             (APB1PERIPH_BASE + 0xd0000U)
#define I2C1_BASE             (APB1PERIPH_BASE + 0xe0000U)
#define QSPI_BASE             (APB1PERIPH_BASE + 0xf0000U)

/*!< TIMER */
#define TIMER0_BASE            (TIMER_BASE + 0x0000U)
#define TIMER1_BASE            (TIMER_BASE + 0x0020U)
#define TIMER2_BASE            (TIMER_BASE + 0x0040U)
#define TIMER3_BASE            (TIMER_BASE + 0x0060U)

/*!< GPIO */
#define GPIOA_BASE             (GPIO_BASE + 0x0000U)
#define GPIOB_BASE             (GPIO_BASE + 0x1000U)
#define GPIOC_BASE             (GPIO_BASE + 0x2000U)
#define GPIOD_BASE             (GPIO_BASE + 0x3000U)

/*!< PTC */
#define PWM0_BASE             (PWM_BASE + 0x0000U)
#define PWM1_BASE             (PWM_BASE + 0x0010U)
#define PWM2_BASE             (PWM_BASE + 0x0020U)
#define PWM3_BASE             (PWM_BASE + 0x0030U)

/**
  * @}
  */

/** @addtogroup Peripheral_declaration
  * @{
  */
#define DMA                 ((DMA_TypeDef *) DMA_BASE)
#define TIMER0              ((TIMER_TypeDef *) TIMER0_BASE)
#define TIMER1              ((TIMER_TypeDef *) TIMER1_BASE)
#define TIMER2              ((TIMER_TypeDef *) TIMER2_BASE)
#define TIMER3              ((TIMER_TypeDef *) TIMER3_BASE)
#define RTC                 ((RTC_TypeDef *) RTC_BASE)
#define WDT                 ((WDT_TypeDef *) WDT_BASE)
#define GPIOA               ((GPIO_TypeDef *) GPIOA_BASE)
#define GPIOB               ((GPIO_TypeDef *) GPIOB_BASE)
#define GPIOC               ((GPIO_TypeDef *) GPIOC_BASE)
#define GPIOD               ((GPIO_TypeDef *) GPIOD_BASE)
#define PWM0                ((PWM_TypeDef *) PWM0_BASE)
#define PWM1                ((PWM_TypeDef *) PWM1_BASE)
#define PWM2                ((PWM_TypeDef *) PWM2_BASE)
#define PWM3                ((PWM_TypeDef *) PWM3_BASE)
#define SYSCTRL             ((SYSCTRL_TypeDef *) SYSCTRL_BASE)
#define EXTI                ((EXTI_TypeDef *) EXTI_BASE)
#define SPI0                ((SPI_TypeDef *) SPI0_BASE)
#define SPI1                ((SPI_TypeDef *) SPI1_BASE)
#define UART0               ((UART_TypeDef *) UART0_BASE)
#define UART1               ((UART1_TypeDef *) UART1_BASE)
#define UART2               ((UART_TypeDef *) UART2_BASE)
#define I2C0                ((I2C_TypeDef *) I2C0_BASE)
#define I2C1                ((I2C_TypeDef *) I2C1_BASE)
#define QSPI                ((QSPI_TypeDef *) QSPI_BASE)
#define AES                 ((AES_TypeDef *) AES_BASE)

/**
  * @}
  */

/** @addtogroup Exported_constants
  * @{
  */

enum
{
    GPIO_A0             = (0),
    GPIO_A1             = (1),
    GPIO_A2             = (2),
    GPIO_A3             = (3),
    GPIO_A4             = (4),
    GPIO_A5             = (5),
    GPIO_A6             = (6),
    GPIO_A7             = (7),
    GPIO_B0             = (8),
    GPIO_B1             = (9),
    GPIO_B2             = (10),
    GPIO_B3             = (11),
    GPIO_B4             = (12),
    GPIO_B5             = (13),
    GPIO_B6             = (14),
    GPIO_B7             = (15),
    GPIO_MAX            = (16),
};

enum
{
///PMUX func
    IO_GPIO             = (0),
    IO_UART0_TXD        = (1),
    IO_UART0_RXD        = (2),
    IO_UART1_TXD        = (3),
    IO_UART1_RXD        = (4),
    IO_I2C0_SCL         = (5),
    IO_I2C0_SDA         = (6),
    IO_I2C1_SCL         = (7),
    IO_I2C1_SDA         = (8),
    IO_SPI0_CLK         = (9),
    IO_SPI0_RXD         = (10),
    IO_SPI0_TXD         = (11),
    IO_SPI0_CS          = (12),
    IO_SPI1_CLK         = (13),
    IO_SPI1_RXD         = (14),
    IO_SPI1_TXD         = (15),
    IO_SPI1_CS          = (16),
    IO_PWM0             = (17),
    IO_PWM1             = (18),
    IO_PWM2             = (19),
    IO_PWM3             = (20),
    IO_A03_UART0_SIRIN  = (21),
    IO_A47_UART1_CTSIN1 = (21),
    IO_B03_UART0_SIROUT = (21),
    IO_B47_UART1_RTSN1  = (21),
    IO_UART0_TXD_MSU0   = (22),
    IO_UART0_RXD_MSU0   = (23),
    IO_A_CLK_OUT0       = (24),
    IO_B_EXTINT         = (24),
};

  /** @addtogroup Peripheral_Registers_Bits_Definition
  * @{
  */

/******************************************************************************/
/*                         Peripheral Registers_Bits_Definition               */
/******************************************************************************/

/******************************************************************************/
/*                                                                            */
/*                        AES                                                 */
/*                                                                            */
/******************************************************************************/
/* -------- AES_CR : (AES Offset: 0x00) Control Register -------- */
#define AES_CR_START        (0x1u << 0) /**< \brief (AES_CR) Start Processing */
#define AES_CR_SWRST        (0x1u << 8) /**< \brief (AES_CR) Software Reset */
/* -------- AES_MR : (AES Offset: 0x04) Mode Register -------- */
#define AES_MR_CIPHER       (0x1u << 0) /**< \brief (AES_MR) Processing Mode */
#define AES_MR_GTAGEN       (0x1u << 1) /**< \brief (AES_MR) GCM Automatic Tag Generation Enable */
#define AES_MR_DUALBUFF     (0x1u << 3) /**< \brief (AES_MR) Dual Input Buffer */
#define AES_MR_DUALBUFF_INACTIVE    (0x0u << 3) /**< \brief (AES_MR) AES_IDATARx cannot be written during processing of previous block. */
#define AES_MR_DUALBUFF_ACTIVE      (0x1u << 3) /**< \brief (AES_MR) AES_IDATARx can be written during processing of previous block when SMOD = 0x2. It speeds up the overall runtime of large files. */
#define AES_MR_PROCDLY_Pos  4
#define AES_MR_PROCDLY_Msk  (0xfu << AES_MR_PROCDLY_Pos) /**< \brief (AES_MR) Processing Delay */
#define AES_MR_PROCDLY(value)       ((AES_MR_PROCDLY_Msk & ((value) << AES_MR_PROCDLY_Pos)))
#define AES_MR_SMOD_Pos     8
#define AES_MR_SMOD_Msk     (0x3u << AES_MR_SMOD_Pos) /**< \brief (AES_MR) Start Mode */
#define AES_MR_SMOD_MANUAL_START    (0x0u << 8) /**< \brief (AES_MR) Manual Mode */
#define AES_MR_SMOD_AUTO_START      (0x1u << 8) /**< \brief (AES_MR) Auto Mode */
#define AES_MR_SMOD_IDATAR0_START   (0x2u << 8) /**< \brief (AES_MR) AES_IDATAR0 access only Auto Mode */
#define AES_MR_KEYSIZE_Pos  10
#define AES_MR_KEYSIZE_Msk  (0x3u << AES_MR_KEYSIZE_Pos) /**< \brief (AES_MR) Key Size */
#define AES_MR_KEYSIZE_AES128       (0x0u << 10) /**< \brief (AES_MR) AES Key Size is 128 bits */
#define AES_MR_KEYSIZE_AES192       (0x1u << 10) /**< \brief (AES_MR) AES Key Size is 192 bits */
#define AES_MR_KEYSIZE_AES256       (0x2u << 10) /**< \brief (AES_MR) AES Key Size is 256 bits */
#define AES_MR_OPMOD_Pos    12
#define AES_MR_OPMOD_Msk    (0x7u << AES_MR_OPMOD_Pos) /**< \brief (AES_MR) Operation Mode */
#define AES_MR_OPMOD_ECB    (0x0u << 12) /**< \brief (AES_MR) ECB: Electronic Code Book mode */
#define AES_MR_OPMOD_CBC    (0x1u << 12) /**< \brief (AES_MR) CBC: Cipher Block Chaining mode */
#define AES_MR_OPMOD_OFB    (0x2u << 12) /**< \brief (AES_MR) OFB: Output Feedback mode */
#define AES_MR_OPMOD_CFB    (0x3u << 12) /**< \brief (AES_MR) CFB: Cipher Feedback mode */
#define AES_MR_OPMOD_CTR    (0x4u << 12) /**< \brief (AES_MR) CTR: Counter mode (16-bit internal counter) */
#define AES_MR_OPMOD_GCM    (0x5u << 12) /**< \brief (AES_MR) GCM: Galois Counter mode */
#define AES_MR_LOD          (0x1u << 15) /**< \brief (AES_MR) Last Output Data Mode */
#define AES_MR_CFBS_Pos     16
#define AES_MR_CFBS_Msk     (0x7u << AES_MR_CFBS_Pos) /**< \brief (AES_MR) Cipher Feedback Data Size */
#define AES_MR_CFBS_SIZE_128BIT     (0x0u << 16) /**< \brief (AES_MR) 128-bit */
#define AES_MR_CFBS_SIZE_64BIT      (0x1u << 16) /**< \brief (AES_MR) 64-bit */
#define AES_MR_CFBS_SIZE_32BIT      (0x2u << 16) /**< \brief (AES_MR) 32-bit */
#define AES_MR_CFBS_SIZE_16BIT      (0x3u << 16) /**< \brief (AES_MR) 16-bit */
#define AES_MR_CFBS_SIZE_8BIT       (0x4u << 16) /**< \brief (AES_MR) 8-bit */
#define AES_MR_CKEY_Pos     20
#define AES_MR_CKEY_Msk     (0xfu << AES_MR_CKEY_Pos) /**< \brief (AES_MR) Key */
#define AES_MR_CKEY_PASSWD  (0xEu << 20) /**< \brief (AES_MR) This field must be written with 0xE the first time that AES_MR is programmed. For subsequent programming of the AES_MR, any value can be written, including that of 0xE.Always reads as 0. */
/* -------- AES_IER : (AES Offset: 0x10) Interrupt Enable Register -------- */
#define AES_IER_DATRDY      (0x1u << 0) /**< \brief (AES_IER) Data Ready Interrupt Enable */
#define AES_IER_ENDRX       (0x1u << 1) /**< \brief (AES_IER) End of Receive Buffer Interrupt Enable */
#define AES_IER_ENDTX       (0x1u << 2) /**< \brief (AES_IER) End of Transmit Buffer Interrupt Enable */
#define AES_IER_RXBUFF      (0x1u << 3) /**< \brief (AES_IER) Receive Buffer Full Interrupt Enable */
#define AES_IER_TXBUFE      (0x1u << 4) /**< \brief (AES_IER) Transmit Buffer Empty Interrupt Enable */
#define AES_IER_URAD        (0x1u << 8) /**< \brief (AES_IER) Unspecified Register Access Detection Interrupt Enable */
/* -------- AES_IDR : (AES Offset: 0x14) Interrupt Disable Register -------- */
#define AES_IDR_DATRDY      (0x1u << 0) /**< \brief (AES_IDR) Data Ready Interrupt Disable */
#define AES_IDR_ENDRX       (0x1u << 1) /**< \brief (AES_IDR) End of Receive Buffer Interrupt Disable */
#define AES_IDR_ENDTX       (0x1u << 2) /**< \brief (AES_IDR) End of Transmit Buffer Interrupt Disable */
#define AES_IDR_RXBUFF      (0x1u << 3) /**< \brief (AES_IDR) Receive Buffer Full Interrupt Disable */
#define AES_IDR_TXBUFE      (0x1u << 4) /**< \brief (AES_IDR) Transmit Buffer Empty Interrupt Disable */
#define AES_IDR_URAD        (0x1u << 8) /**< \brief (AES_IDR) Unspecified Register Access Detection Interrupt Disable */
/* -------- AES_IMR : (AES Offset: 0x18) Interrupt Mask Register -------- */
#define AES_IMR_DATRDY      (0x1u << 0) /**< \brief (AES_IMR) Data Ready Interrupt Mask */
#define AES_IMR_ENDRX       (0x1u << 1) /**< \brief (AES_IMR) End of Receive Buffer Interrupt Mask */
#define AES_IMR_ENDTX       (0x1u << 2) /**< \brief (AES_IMR) End of Transmit Buffer Interrupt Mask */
#define AES_IMR_RXBUFF      (0x1u << 3) /**< \brief (AES_IMR) Receive Buffer Full Interrupt Mask */
#define AES_IMR_TXBUFE      (0x1u << 4) /**< \brief (AES_IMR) Transmit Buffer Empty Interrupt Mask */
#define AES_IMR_URAD        (0x1u << 8) /**< \brief (AES_IMR) Unspecified Register Access Detection Interrupt Mask */
/* -------- AES_ISR : (AES Offset: 0x1C) Interrupt Status Register -------- */
#define AES_ISR_DATRDY      (0x1u << 0) /**< \brief (AES_ISR) Data Ready */
#define AES_ISR_ENDRX       (0x1u << 1) /**< \brief (AES_ISR) End of RX Buffer */
#define AES_ISR_ENDTX       (0x1u << 2) /**< \brief (AES_ISR) End of TX Buffer */
#define AES_ISR_RXBUFF      (0x1u << 3) /**< \brief (AES_ISR) RX Buffer Full */
#define AES_ISR_TXBUFE      (0x1u << 4) /**< \brief (AES_ISR) TX Buffer Empty */
#define AES_ISR_URAD        (0x1u << 8) /**< \brief (AES_ISR) Unspecified Register Access Detection Status */
#define AES_ISR_URAT_Pos    12
#define AES_ISR_URAT_Msk    (0xfu << AES_ISR_URAT_Pos) /**< \brief (AES_ISR) Unspecified Register Access: */
#define AES_ISR_URAT_IDR_WR_PROCESSING  (0x0u << 12) /**< \brief (AES_ISR) Input Data Register written during the data processing when SMOD = 0x2 mode. */
#define AES_ISR_URAT_ODR_RD_PROCESSING  (0x1u << 12) /**< \brief (AES_ISR) Output Data Register read during the data processing. */
#define AES_ISR_URAT_MR_WR_PROCESSING   (0x2u << 12) /**< \brief (AES_ISR) Mode Register written during the data processing. */
#define AES_ISR_URAT_ODR_RD_SUBKGEN     (0x3u << 12) /**< \brief (AES_ISR) Output Data Register read during the sub-keys generation. */
#define AES_ISR_URAT_MR_WR_SUBKGEN      (0x4u << 12) /**< \brief (AES_ISR) Mode Register written during the sub-keys generation. */
#define AES_ISR_URAT_WOR_RD_ACCESS      (0x5u << 12) /**< \brief (AES_ISR) Write-only register read access. */
#define AES_ISR_TAGRDY                  (0x1u << 16) /**< \brief (AES_ISR) GCM Tag Ready */
/* -------- AES_KEYWR[8] : (AES Offset: 0x20) Key Word Register -------- */
#define AES_KEYWR_KEYW_Pos      0
#define AES_KEYWR_KEYW_Msk      (0xffffffffu << AES_KEYWR_KEYW_Pos) /**< \brief (AES_KEYWR[8]) Key Word */
#define AES_KEYWR_KEYW(value)   ((AES_KEYWR_KEYW_Msk & ((value) << AES_KEYWR_KEYW_Pos)))
/* -------- AES_IDATAR[4] : (AES Offset: 0x40) Input Data Register -------- */
#define AES_IDATAR_IDATA_Pos    0
#define AES_IDATAR_IDATA_Msk    (0xffffffffu << AES_IDATAR_IDATA_Pos) /**< \brief (AES_IDATAR[4]) Input Data Word */
#define AES_IDATAR_IDATA(value) ((AES_IDATAR_IDATA_Msk & ((value) << AES_IDATAR_IDATA_Pos)))
/* -------- AES_ODATAR[4] : (AES Offset: 0x50) Output Data Register -------- */
#define AES_ODATAR_ODATA_Pos    0
#define AES_ODATAR_ODATA_Msk    (0xffffffffu << AES_ODATAR_ODATA_Pos) /**< \brief (AES_ODATAR[4]) Output Data */
/* -------- AES_IVR[4] : (AES Offset: 0x60) Initialization Vector Register -------- */
#define AES_IVR_IV_Pos          0
#define AES_IVR_IV_Msk          (0xffffffffu << AES_IVR_IV_Pos) /**< \brief (AES_IVR[4]) Initialization Vector */
#define AES_IVR_IV(value)       ((AES_IVR_IV_Msk & ((value) << AES_IVR_IV_Pos)))
/* -------- AES_AADLENR : (AES Offset: 0x70) Additional Authenticated Data Length Register -------- */
#define AES_AADLENR_AADLEN_Pos  0
#define AES_AADLENR_AADLEN_Msk  (0xffffffffu << AES_AADLENR_AADLEN_Pos) /**< \brief (AES_AADLENR) AAD Length */
#define AES_AADLENR_AADLEN(value) ((AES_AADLENR_AADLEN_Msk & ((value) << AES_AADLENR_AADLEN_Pos)))
/* -------- AES_CLENR : (AES Offset: 0x74) Plaintext/Ciphertext Length Register -------- */
#define AES_CLENR_CLEN_Pos      0
#define AES_CLENR_CLEN_Msk      (0xffffffffu << AES_CLENR_CLEN_Pos) /**< \brief (AES_CLENR) Plaintext/Ciphertext Length */
#define AES_CLENR_CLEN(value)   ((AES_CLENR_CLEN_Msk & ((value) << AES_CLENR_CLEN_Pos)))
/* -------- AES_GHASHR[4] : (AES Offset: 0x78) GCM Intermediate Hash Word Register -------- */
#define AES_GHASHR_GHASH_Pos    0
#define AES_GHASHR_GHASH_Msk    (0xffffffffu << AES_GHASHR_GHASH_Pos) /**< \brief (AES_GHASHR[4]) Intermediate GCM Hash Word x */
#define AES_GHASHR_GHASH(value) ((AES_GHASHR_GHASH_Msk & ((value) << AES_GHASHR_GHASH_Pos)))
/* -------- AES_TAGR[4] : (AES Offset: 0x88) GCM Authentication Tag Word Register -------- */
#define AES_TAGR_TAG_Pos        0
#define AES_TAGR_TAG_Msk        (0xffffffffu << AES_TAGR_TAG_Pos) /**< \brief (AES_TAGR[4]) GCM Authentication Tag x */
/* -------- AES_CTRR : (AES Offset: 0x98) GCM Encryption Counter Value Register -------- */
#define AES_CTRR_CTR_Pos        0
#define AES_CTRR_CTR_Msk        (0xffffffffu << AES_CTRR_CTR_Pos) /**< \brief (AES_CTRR) GCM Encryption Counter */
/* -------- AES_GCMHR[4] : (AES Offset: 0x9C) GCM H World Register -------- */
#define AES_GCMHR_H_Pos         0
#define AES_GCMHR_H_Msk         (0xffffffffu << AES_GCMHR_H_Pos) /**< \brief (AES_GCMHR[4]) GCM H word x */
#define AES_GCMHR_H(value)      ((AES_GCMHR_H_Msk & ((value) << AES_GCMHR_H_Pos)))
/* -------- AES_RPR : (AES Offset: 0x100) Receive Pointer Register -------- */
#define AES_RPR_RXPTR_Pos       0
#define AES_RPR_RXPTR_Msk       (0xffffffffu << AES_RPR_RXPTR_Pos) /**< \brief (AES_RPR) Receive Pointer Register */
#define AES_RPR_RXPTR(value)    ((AES_RPR_RXPTR_Msk & ((value) << AES_RPR_RXPTR_Pos)))
/* -------- AES_RCR : (AES Offset: 0x104) Receive Counter Register -------- */
#define AES_RCR_RXCTR_Pos       0
#define AES_RCR_RXCTR_Msk       (0xffffu << AES_RCR_RXCTR_Pos) /**< \brief (AES_RCR) Receive Counter Register */
#define AES_RCR_RXCTR(value)    ((AES_RCR_RXCTR_Msk & ((value) << AES_RCR_RXCTR_Pos)))
/* -------- AES_TPR : (AES Offset: 0x108) Transmit Pointer Register -------- */
#define AES_TPR_TXPTR_Pos       0
#define AES_TPR_TXPTR_Msk       (0xffffffffu << AES_TPR_TXPTR_Pos) /**< \brief (AES_TPR) Transmit Counter Register */
#define AES_TPR_TXPTR(value)    ((AES_TPR_TXPTR_Msk & ((value) << AES_TPR_TXPTR_Pos)))
/* -------- AES_TCR : (AES Offset: 0x10C) Transmit Counter Register -------- */
#define AES_TCR_TXCTR_Pos       0
#define AES_TCR_TXCTR_Msk       (0xffffu << AES_TCR_TXCTR_Pos) /**< \brief (AES_TCR) Transmit Counter Register */
#define AES_TCR_TXCTR(value)    ((AES_TCR_TXCTR_Msk & ((value) << AES_TCR_TXCTR_Pos)))
/* -------- AES_RNPR : (AES Offset: 0x110) Receive Next Pointer Register -------- */
#define AES_RNPR_RXNPTR_Pos     0
#define AES_RNPR_RXNPTR_Msk     (0xffffffffu << AES_RNPR_RXNPTR_Pos) /**< \brief (AES_RNPR) Receive Next Pointer */
#define AES_RNPR_RXNPTR(value)  ((AES_RNPR_RXNPTR_Msk & ((value) << AES_RNPR_RXNPTR_Pos)))
/* -------- AES_RNCR : (AES Offset: 0x114) Receive Next Counter Register -------- */
#define AES_RNCR_RXNCTR_Pos     0
#define AES_RNCR_RXNCTR_Msk     (0xffffu << AES_RNCR_RXNCTR_Pos) /**< \brief (AES_RNCR) Receive Next Counter */
#define AES_RNCR_RXNCTR(value)  ((AES_RNCR_RXNCTR_Msk & ((value) << AES_RNCR_RXNCTR_Pos)))
/* -------- AES_TNPR : (AES Offset: 0x118) Transmit Next Pointer Register -------- */
#define AES_TNPR_TXNPTR_Pos     0
#define AES_TNPR_TXNPTR_Msk     (0xffffffffu << AES_TNPR_TXNPTR_Pos) /**< \brief (AES_TNPR) Transmit Next Pointer */
#define AES_TNPR_TXNPTR(value)  ((AES_TNPR_TXNPTR_Msk & ((value) << AES_TNPR_TXNPTR_Pos)))
/* -------- AES_TNCR : (AES Offset: 0x11C) Transmit Next Counter Register -------- */
#define AES_TNCR_TXNCTR_Pos     0
#define AES_TNCR_TXNCTR_Msk     (0xffffu << AES_TNCR_TXNCTR_Pos) /**< \brief (AES_TNCR) Transmit Counter Next */
#define AES_TNCR_TXNCTR(value)  ((AES_TNCR_TXNCTR_Msk & ((value) << AES_TNCR_TXNCTR_Pos)))
/* -------- AES_PTCR : (AES Offset: 0x120) Transfer Control Register -------- */
#define AES_PTCR_RXTEN          (0x1u << 0) /**< \brief (AES_PTCR) Receiver Transfer Enable */
#define AES_PTCR_RXTDIS         (0x1u << 1) /**< \brief (AES_PTCR) Receiver Transfer Disable */
#define AES_PTCR_TXTEN          (0x1u << 8) /**< \brief (AES_PTCR) Transmitter Transfer Enable */
#define AES_PTCR_TXTDIS         (0x1u << 9) /**< \brief (AES_PTCR) Transmitter Transfer Disable */
/* -------- AES_PTSR : (AES Offset: 0x124) Transfer Status Register -------- */
#define AES_PTSR_RXTEN          (0x1u << 0) /**< \brief (AES_PTSR) Receiver Transfer Enable */
#define AES_PTSR_TXTEN          (0x1u << 8) /**< \brief (AES_PTSR) Transmitter Transfer Enable */

/******************************************************************************/
/*                                                                            */
/*                        DMA                                                 */
/*                                                                            */
/******************************************************************************/
/********************  Bit definition for DMA_INTST register  *******************/
#define DMA_INTST_CH0      ((uint32_t)0x00000001U)
#define DMA_INTST_CH1      ((uint32_t)0x00000002U)

/********************  Bit definition for DMA_INTTCST register  *******************/
#define DMA_INTTCST_CH0      ((uint32_t)0x00000001U)
#define DMA_INTTCST_CH1      ((uint32_t)0x00000002U)

/********************  Bit definition for DMA_INTTCCLEAR register  *******************/
#define DMA_INTTCCLEAR_CH0      ((uint32_t)0x00000001U)
#define DMA_INTTCCLEAR_CH1      ((uint32_t)0x00000002U)

/********************  Bit definition for DMA_CONFIG register  *******************/
#define DMA_CONFIG_EN                   ((uint32_t)0x00000001U)
#define DMA_CONFIG_EndianMode           ((uint32_t)0x00000002U)

/********************  Bit definition for DMA_CONTROL register  *******************/
#define DMA_CONTROL_TransferSize_MASK           ((uint32_t)0x00000FFFU)
#define DMA_CONTROL_TransferSize_POS            ((uint32_t)0U)
#define DMA_CONTROL_SBSize_MASK                 ((uint32_t)0x00007000U)
#define DMA_CONTROL_SBSize_POS                  ((uint32_t)12U)
#define DMA_CONTROL_DBSize_MASK                 ((uint32_t)0x00038000U)
#define DMA_CONTROL_DBSize_POS                   ((uint32_t)15U)
#define DMA_CONTROL_SWidth_MASK                 ((uint32_t)0x001C0000U)
#define DMA_CONTROL_SWidth_POS                  ((uint32_t)18U)
#define DMA_CONTROL_DWidth_MASK                 ((uint32_t)0x00E00000U)
#define DMA_CONTROL_DWidth_POS                  ((uint32_t)21U)
#define DMA_CONTROL_SrcInc                      ((uint32_t)0x04000000U)
#define DMA_CONTROL_DesInc                      ((uint32_t)0x08000000U)
#define DMA_CONTROL_Protection_MASK             ((uint32_t)0x30000000U)
#define DMA_CONTROL_Protection_POS              ((uint32_t)28U)
#define DMA_CONTROL_TerminalcntInt_EN           ((uint32_t)0x80000000U)

/********************  Bit definition for DMA_CHCONFIG register  *******************/
#define DMA_CHCONFIG_EN                         ((uint32_t)0x00000001U)
#define DMA_CHCONFIG_SrcPeripheral_MASK         ((uint32_t)0x0000001EU)
#define DMA_CHCONFIG_SrcPeripheral_POS          ((uint32_t)1U)
#define DMA_CHCONFIG_DesPeripheral_MASK         ((uint32_t)0x000003C0U)
#define DMA_CHCONFIG_DesPeripheral_POS          ((uint32_t)6U)
#define DMA_CHCONFIG_TransType_MASK             ((uint32_t)0x00003800U)
#define DMA_CHCONFIG_TransType_POS              ((uint32_t)11U)
#define DMA_CHCONFIG_InterrMask                 ((uint32_t)0x00004000U)
#define DMA_CHCONFIG_TrmlcntMask                ((uint32_t)0x00008000U)
#define DMA_CHCONFIG_Lock_MASK                  ((uint32_t)0x00070000U)
#define DMA_CHCONFIG_Lock_POS                   ((uint32_t)13U)
#define DMA_CHCONFIG_ChannelActive              ((uint32_t)0x00080000U)
#define DMA_CHCONFIG_Halt                       ((uint32_t)0x00100000U)

/******************************************************************************/
/*                                                                            */
/*                        EXTI                                                */
/*                                                                            */
/******************************************************************************/
/********************  Bit definition for EXTI_CTRL register  *******************/
#define EXTI_CTRL_CH_MASK       ((uint32_t)0x000000FFU)
#define EXTI_CTRL_CH_POS        ((uint32_t)0U)
#define EXTI_CTRL_TYPE_MASK     ((uint32_t)0x00FFFF00U)
#define EXTI_CTRL_TYPE_POS      ((uint32_t)8)
#define EXTI_CTRL_EN            ((uint32_t)0x01000000U)

/********************  Bit definition for EXTI_STATUS register  *******************/
#define EXTI_STATUS_CH0         ((uint32_t)0x00000001U)
#define EXTI_STATUS_CH1         ((uint32_t)0x00000002U)
#define EXTI_STATUS_CH2         ((uint32_t)0x00000004U)
#define EXTI_STATUS_CH3         ((uint32_t)0x00000008U)
#define EXTI_STATUS_CH4         ((uint32_t)0x00000010U)
#define EXTI_STATUS_CH5         ((uint32_t)0x00000020U)
#define EXTI_STATUS_CH6         ((uint32_t)0x00000040U)
#define EXTI_STATUS_CH7         ((uint32_t)0x00000080U)

/******************************************************************************/
/*                                                                            */
/*                        GPIO                                                */
/*                                                                            */
/******************************************************************************/

/******************************************************************************/
/*                                                                            */
/*                        I2C                                                 */
/*                                                                            */
/******************************************************************************/
/********************  Bit definition for I2C_PRERLO register  *******************/
#define I2C_PRERLO_MASK     ((uint32_t)0x000000FFU)
#define I2C_PRERLO_POS      ((uint32_t)0U)

/********************  Bit definition for I2C_PRERHI register  *******************/
#define I2C_PRERHI_MASK     ((uint32_t)0x000000FFU)
#define I2C_PRERHI_POS      ((uint32_t)0U)

/********************  Bit definition for I2C_CR register  *******************/
#define I2C_CR_INTEN     ((uint32_t)0x00000040U)
#define I2C_CR_INTDIS    ((uint32_t)0x00000000U)
#define I2C_CR_EN        ((uint32_t)0x00000080U)
#define I2C_CR_DIS       ((uint32_t)0x00000000U)

/******************************************************************************/
/*                                                                            */
/*                        PWM                                                 */
/*                                                                            */
/******************************************************************************/
/********************  Bit definition for PWM_CTRL register  *******************/
#define PWM_CTRL_EN         ((uint32_t)0x00000001U)
#define PWM_CTRL_OUTEN      ((uint32_t)0x00000008U)
#define PWM_CTRL_SINGLE     ((uint32_t)0x00000010U)

/****************************************************************************
 * Controller's configuration and status register (offset from QSPI_BASE)
 ****************************************************************************/
#define CQSPI_REG_CONFIG                    0x00
#define CQSPI_REG_CONFIG_ENABLE             BIT(0)
#define CQSPI_REG_CONFIG_CLK_POL            BIT(1)
#define CQSPI_REG_CONFIG_CLK_PHA            BIT(2)
#define CQSPI_REG_CONFIG_DIRECT             BIT(7)
#define CQSPI_REG_CONFIG_DECODE             BIT(9)
#define CQSPI_REG_CONFIG_EN_XIP_NEXT_READ   BIT(17)
#define CQSPI_REG_CONFIG_XIP_IMM            BIT(18)
#define CQSPI_REG_CONFIG_CHIPSELECT_LSB     10
#define CQSPI_REG_CONFIG_BAUD_LSB           19
#define CQSPI_REG_CONFIG_IDLE_LSB           31
#define CQSPI_REG_CONFIG_CHIPSELECT_MASK    0xF
#define CQSPI_REG_CONFIG_BAUD_MASK          0xF

#define CQSPI_REG_RD_INSTR                  0x04
#define CQSPI_REG_RD_INSTR_OPCODE_LSB       0
#define CQSPI_REG_RD_INSTR_TYPE_INSTR_LSB   8
#define CQSPI_REG_RD_INSTR_TYPE_ADDR_LSB    12
#define CQSPI_REG_RD_INSTR_TYPE_DATA_LSB    16
#define CQSPI_REG_RD_INSTR_MODE_EN_LSB      20
#define CQSPI_REG_RD_INSTR_DUMMY_LSB        24
#define CQSPI_REG_RD_INSTR_TYPE_INSTR_MASK  0x3
#define CQSPI_REG_RD_INSTR_TYPE_ADDR_MASK   0x3
#define CQSPI_REG_RD_INSTR_TYPE_DATA_MASK   0x3
#define CQSPI_REG_RD_INSTR_DUMMY_MASK       0x1F

#define CQSPI_REG_WR_INSTR                  0x08
#define CQSPI_REG_WR_INSTR_OPCODE_LSB       0

#define CQSPI_REG_DELAY                 0x0C
#define CQSPI_REG_DELAY_TSLCH_LSB       0
#define CQSPI_REG_DELAY_TCHSH_LSB       8
#define CQSPI_REG_DELAY_TSD2D_LSB       16
#define CQSPI_REG_DELAY_TSHSL_LSB       24
#define CQSPI_REG_DELAY_TSLCH_MASK      0xFF
#define CQSPI_REG_DELAY_TCHSH_MASK      0xFF
#define CQSPI_REG_DELAY_TSD2D_MASK      0xFF
#define CQSPI_REG_DELAY_TSHSL_MASK      0xFF

#define CQSPI_REG_RD_DATA_CAPTURE               0x10
#define CQSPI_REG_RD_DATA_CAPTURE_BYPASS        BIT(0)
#define CQSPI_REG_RD_DATA_CAPTURE_DELAY_LSB     1
#define CQSPI_REG_RD_DATA_CAPTURE_DELAY_MASK    0xF

#define CQSPI_REG_SIZE                      0x14
#define CQSPI_REG_SIZE_ADDRESS_LSB          0
#define CQSPI_REG_SIZE_PAGE_LSB             4
#define CQSPI_REG_SIZE_BLOCK_LSB            16
#define CQSPI_REG_SIZE_ADDRESS_MASK         0xF
#define CQSPI_REG_SIZE_PAGE_MASK            0xFFF
#define CQSPI_REG_SIZE_BLOCK_MASK           0x3F

#define CQSPI_REG_SRAMPARTITION             0x18
#define CQSPI_REG_INDIRECTTRIGGER           0x1C

#define CQSPI_REG_REMAP                     0x24
#define CQSPI_REG_MODE_BIT                  0x28

#define CQSPI_REG_SDRAMLEVEL                0x2C
#define CQSPI_REG_SDRAMLEVEL_RD_LSB         0
#define CQSPI_REG_SDRAMLEVEL_WR_LSB         16
#define CQSPI_REG_SDRAMLEVEL_RD_MASK        0xFFFF
#define CQSPI_REG_SDRAMLEVEL_WR_MASK        0xFFFF

#define CQSPI_REG_IRQSTATUS                 0x40
#define CQSPI_REG_IRQMASK                   0x44

#define CQSPI_REG_INDIRECTRD                0x60
#define CQSPI_REG_INDIRECTRD_START          BIT(0)
#define CQSPI_REG_INDIRECTRD_CANCEL         BIT(1)
#define CQSPI_REG_INDIRECTRD_INPROGRESS     BIT(2)
#define CQSPI_REG_INDIRECTRD_DONE           BIT(5)

#define CQSPI_REG_INDIRECTRDWATERMARK       0x64
#define CQSPI_REG_INDIRECTRDSTARTADDR       0x68
#define CQSPI_REG_INDIRECTRDBYTES           0x6C

#define CQSPI_REG_CMDCTRL                   0x90
#define CQSPI_REG_CMDCTRL_EXECUTE           BIT(0)
#define CQSPI_REG_CMDCTRL_INPROGRESS        BIT(1)
#define CQSPI_REG_CMDCTRL_DUMMY_LSB         7
#define CQSPI_REG_CMDCTRL_WR_BYTES_LSB      12
#define CQSPI_REG_CMDCTRL_WR_EN_LSB         15
#define CQSPI_REG_CMDCTRL_ADD_BYTES_LSB     16
#define CQSPI_REG_CMDCTRL_ADDR_EN_LSB       19
#define CQSPI_REG_CMDCTRL_RD_BYTES_LSB      20
#define CQSPI_REG_CMDCTRL_RD_EN_LSB         23
#define CQSPI_REG_CMDCTRL_OPCODE_LSB        24
#define CQSPI_REG_CMDCTRL_DUMMY_MASK        0x1F
#define CQSPI_REG_CMDCTRL_WR_BYTES_MASK     0x7
#define CQSPI_REG_CMDCTRL_ADD_BYTES_MASK    0x3
#define CQSPI_REG_CMDCTRL_RD_BYTES_MASK     0x7
#define CQSPI_REG_CMDCTRL_OPCODE_MASK       0xFF

#define CQSPI_REG_INDIRECTWR            0x70
#define CQSPI_REG_INDIRECTWR_START      BIT(0)
#define CQSPI_REG_INDIRECTWR_CANCEL     BIT(1)
#define CQSPI_REG_INDIRECTWR_INPROGRESS     BIT(2)
#define CQSPI_REG_INDIRECTWR_DONE       BIT(5)

#define CQSPI_REG_INDIRECTWRWATERMARK       0x74
#define CQSPI_REG_INDIRECTWRSTARTADDR       0x78
#define CQSPI_REG_INDIRECTWRBYTES       0x7C

#define CQSPI_REG_CMDADDRESS            0x94
#define CQSPI_REG_CMDREADDATALOWER      0xA0
#define CQSPI_REG_CMDREADDATAUPPER      0xA4
#define CQSPI_REG_CMDWRITEDATALOWER     0xA8
#define CQSPI_REG_CMDWRITEDATAUPPER     0xAC

#define CQSPI_REG_IS_IDLE(base)                 \
    ((readl((uint8_t *)base + CQSPI_REG_CONFIG) >>      \
        CQSPI_REG_CONFIG_IDLE_LSB) & 0x1)

#define CQSPI_GET_RD_SRAM_LEVEL(reg_base)           \
    (((readl((uint8_t *)reg_base + CQSPI_REG_SDRAMLEVEL)) >>    \
    CQSPI_REG_SDRAMLEVEL_RD_LSB) & CQSPI_REG_SDRAMLEVEL_RD_MASK)

#define CQSPI_GET_WR_SRAM_LEVEL(reg_base)           \
    (((readl((uint8_t *)reg_base + CQSPI_REG_SDRAMLEVEL)) >>    \
    CQSPI_REG_SDRAMLEVEL_WR_LSB) & CQSPI_REG_SDRAMLEVEL_WR_MASK)

/******************************************************************************/
/*                                                                            */
/*                        RTC                                                 */
/*                                                                            */
/******************************************************************************/
/********************  Bit definition for RTC_CTRL register  *******************/
#define RTC_CTRL_EN                 ((uint32_t)0x00000001U)

/********************  Bit definition for RTC_IMSC register  *******************/
#define RTC_IMSC_ALARM_SET          ((uint32_t)0x00000001U)

/********************  Bit definition for RTC_RIS register  *******************/
#define RTC_RIS_ALARM               ((uint32_t)0x00000001U)

/********************  Bit definition for RTC_RIS register  *******************/
#define RTC_MIS_ALARM               ((uint32_t)0x00000001U)

/********************  Bit definition for RTC_ICR register  *******************/
#define RTC_ICR_ALARM               ((uint32_t)0x00000001U)

/******************************************************************************/
/*                                                                            */
/*                        SPI                                                 */
/*                                                                            */
/******************************************************************************/
/********************  Bit definition for SPI_CR0 register  *******************/
#define SPI_CR0_FMT_MOTO  ((uint32_t)0x00000000U)
#define SPI_CR0_CPOL      ((uint32_t)0x00000000U)
#define SPI_CR0_CPOH      ((uint32_t)0x00000040U)
#define SPI_CR0_CPH0      ((uint32_t)0x00000000U)
#define SPI_CR0_CPH1      ((uint32_t)0x00000080U)
#define SPI_CR0_BPS_MASK  ((uint32_t)0x0000ff00U)
#define SPI_CR0_BPS_POS   ((uint32_t)8U)

/********************  Bit definition for SPI_CR1 register  *******************/
#define SPI_CR1_LOOPBACK  ((uint32_t)0x00000001U)
#define SPI_CR1_NORMAL    ((uint32_t)0x00000000U)
#define SPI_CR1_EN        ((uint32_t)0x00000002U)
#define SPI_CR1_DIS       ((uint32_t)0x00000000U)
#define SPI_CR1_SLAVE     ((uint32_t)0x00000004U)
#define SPI_CR1_MASTER    ((uint32_t)0x00000000U)
#define SPI_CR1_SOD       ((uint32_t)0x00000008U)

/********************  Bit definition for SPI_SR register  *******************/
#define SPI_SR_TFE        ((uint32_t)0x00000001U)
#define SPI_SR_TNF        ((uint32_t)0x00000002U)
#define SPI_SR_RNE        ((uint32_t)0x00000004U)
#define SPI_SR_RFF        ((uint32_t)0x00000008U)
#define SPI_SR_BSY        ((uint32_t)0x00000010U)

/********************  Bit definition for SPI_IMSC register  *******************/
#define SPI_IMSC_ROVER    ((uint32_t)0x00000001U)
#define SPI_IMSC_RTO      ((uint32_t)0x00000002U)
#define SPI_IMSC_RHF      ((uint32_t)0x00000004U)
#define SPI_IMSC_THE      ((uint32_t)0x00000008U)

/********************  Bit definition for SPI_DMACR register  *******************/
#define SPI_DMACR_RXEN    ((uint32_t)0x00000001U)
#define SPI_DMACR_TXEN    ((uint32_t)0x00000002U)

/******************************************************************************/
/*                                                                            */
/*                        SYSCTRL                                             */
/*                                                                            */
/******************************************************************************/
/********************  Bit definition for SYSCTRL_RSTCTRLB register  **********/
#define DSP_RESET       ((uint32_t)0x00000001U)

/********************  Bit definition for SYSCTRL_PMUXB register  ***********/
#define SYSCTRL_PMUXB_0_MASK    ((uint32_t)0x00000001U)
#define SYSCTRL_PMUXB_1_MASK    ((uint32_t)0x00000002U)
#define SYSCTRL_PMUXB_2_MASK    ((uint32_t)0x00000004U)
#define SYSCTRL_PMUXB_3_MASK    ((uint32_t)0x00000008U)

/********************  Bit definition for SYSCTRL_CLKCFG register  ***********/
#define SYSCTRL_CLKCFG_SYSCLK_MASK      ((uint32_t)0x0000000fU)
#define SYSCTRL_CLKCFG_SOURCE_MASK      ((uint32_t)0x00000001U)
#define SYSCTRL_CLKCFG_SYSCLK_SOURCE0   ((uint32_t)0x00000000U)
#define SYSCTRL_CLKCFG_SYSCLK_SOURCE1   ((uint32_t)0x00000001U)
#define SYSCTRL_CLKCFG_SOURCE0_MASK     ((uint32_t)0x00000002U)
#define SYSCTRL_CLKCFG_SOURCE0_OSC32M   ((uint32_t)0x00000000U)
#define SYSCTRL_CLKCFG_SOURCE0_LP       ((uint32_t)0x00000002U)
#define SYSCTRL_CLKCFG_SOURCE1_MASK     ((uint32_t)0x00000004U)
#define SYSCTRL_CLKCFG_SOURCE1_OSC32M   ((uint32_t)0x00000000U)
#define SYSCTRL_CLKCFG_SOURCE1_PLL      ((uint32_t)0x00000004U)
#define SYSCTRL_CLKCFG_CLKOUT0_MASK     ((uint32_t)0x00000070U)
#define SYSCTRL_CLKCFG_CLKOUT0_OSC32M   ((uint32_t)0x00000000U)
#define SYSCTRL_CLKCFG_CLKOUT0_PLL      ((uint32_t)0x00000010U)
#define SYSCTRL_CLKCFG_CLKOUT0_CKOA     ((uint32_t)0x00000020U)
#define SYSCTRL_CLKCFG_CLKOUT0_EN       ((uint32_t)0x00000080U)

/********************  Bit definition for SYSCTRL_CLKDIV0 register  ***********/
#define SYSCTRL_CLKDIV0_SYSCLKDIV_MASK  ((uint32_t)0x000000ffU)
#define SYSCTRL_CLKDIV0_SYSCLKDIV_POS   ((uint32_t)0U)
#define SYSCTRL_CLKDIV0_PLLCLKDIV_MASK  ((uint32_t)0x00ff0000U)
#define SYSCTRL_CLKDIV0_PLLCLKDIV_POS   ((uint32_t)16U)

/********************  Bit definition for SYSCTRL_CLKDIV1 register  ***********/
#define SYSCTRL_CLKDIV1_SPI0CLKDIV_MASK  ((uint32_t)0x000000ffU)
#define SYSCTRL_CLKDIV1_SPI0CLKDIV_POS   ((uint32_t)0U)
#define SYSCTRL_CLKDIV1_SPI1CLKDIV_MASK  ((uint32_t)0x0000ff00U)
#define SYSCTRL_CLKDIV1_SPI1CLKDIV_POS   ((uint32_t)8U)
#define SYSCTRL_CLKDIV1_SPI2CLKDIV_MASK  ((uint32_t)0x00ff0000U)
#define SYSCTRL_CLKDIV1_SPI2CLKDIV_POS   ((uint32_t)16U)
#define SYSCTRL_CLKDIV1_QSPICLKDIV_MASK  ((uint32_t)0xff000000U)
#define SYSCTRL_CLKDIV1_QSPICLKDIV_POS   ((uint32_t)24U)

/********************  Bit definition for SYSCTRL_CLKDIV2 register  ***********/
#define SYSCTRL_CLKDIV2_RTCCLKDIV_MASK  ((uint32_t)0x000fffffU)
#define SYSCTRL_CLKDIV2_RTCCLKDIV_POS   ((uint32_t)0U)
#define SYSCTRL_CLKDIV2_LPCLKDIV_MASK   ((uint32_t)0xfff00000U)
#define SYSCTRL_CLKDIV2_LPCLKDIV_POS    ((uint32_t)20U)

/********************  Bit definition for SYSCTRL_CLKDIV4 register  ***********/
#define SYSCTRL_CLKDIV4_UART0CLKDIV_MASK  ((uint32_t)0x000000ffU)
#define SYSCTRL_CLKDIV4_UART0CLKDIV_POS   ((uint32_t)0U)
#define SYSCTRL_CLKDIV4_UART1CLKDIV_MASK  ((uint32_t)0x0000ff00U)
#define SYSCTRL_CLKDIV4_UART1CLKDIV_POS   ((uint32_t)8U)
#define SYSCTRL_CLKDIV4_UART2CLKDIV_MASK  ((uint32_t)0x00ff0000U)
#define SYSCTRL_CLKDIV4_UART2CLKDIV_POS   ((uint32_t)16U)

/********************  Bit definition for SYSCTRL_RSTCTRLA register  ***********/
#define SYSCTRL_RSTCTRLA_GLOBAL_RESET       ((uint32_t)BIT(31))
#define SYSCTRL_RSTCTRLA_I2C1_RESET         ((uint32_t)BIT(28))
#define SYSCTRL_RSTCTRLA_I2C0_RESET         ((uint32_t)BIT(27))
#define SYSCTRL_RSTCTRLA_UART2_RESET        ((uint32_t)BIT(26))
#define SYSCTRL_RSTCTRLA_UART2_CTRL_RESET   ((uint32_t)BIT(25))
#define SYSCTRL_RSTCTRLA_UART1_RESET        ((uint32_t)BIT(24))
#define SYSCTRL_RSTCTRLA_UART1_CTRL_RESET   ((uint32_t)BIT(23))
#define SYSCTRL_RSTCTRLA_UART0_RESET        ((uint32_t)BIT(22))
#define SYSCTRL_RSTCTRLA_UART0_CTRL_RESET   ((uint32_t)BIT(21))
#define SYSCTRL_RSTCTRLA_QSPI_RESET         ((uint32_t)BIT(20))
#define SYSCTRL_RSTCTRLA_QSPI_CTRL_RESET    ((uint32_t)BIT(19))
#define SYSCTRL_RSTCTRLA_SPI1_RESET         ((uint32_t)BIT(16))
#define SYSCTRL_RSTCTRLA_SPI1_CTRL_RESET    ((uint32_t)BIT(15))
#define SYSCTRL_RSTCTRLA_SPI0_RESET         ((uint32_t)BIT(14))
#define SYSCTRL_RSTCTRLA_SPI0_CTRL_RESET    ((uint32_t)BIT(13))
#define SYSCTRL_RSTCTRLA_EXTI_RESET         ((uint32_t)BIT(12))
#define SYSCTRL_RSTCTRLA_EXTI_CTRL_RESET    ((uint32_t)BIT(11))
#define SYSCTRL_RSTCTRLA_PWM_RESET          ((uint32_t)BIT(10))
#define SYSCTRL_RSTCTRLA_GPIO_RESET         ((uint32_t)BIT(9))
#define SYSCTRL_RSTCTRLA_WDT_RESET          ((uint32_t)BIT(8))
#define SYSCTRL_RSTCTRLA_WDT_CTRL_RESET     ((uint32_t)BIT(7))
#define SYSCTRL_RSTCTRLA_RTC_RESET          ((uint32_t)BIT(6))
#define SYSCTRL_RSTCTRLA_TIMES_RESET        ((uint32_t)BIT(5))
#define SYSCTRL_RSTCTRLA_SYSCTRL_RESET      ((uint32_t)BIT(4))
#define SYSCTRL_RSTCTRLA_DMA_RESET          ((uint32_t)BIT(3))

/********************  Bit definition for SYSCTRL_RSTCTRLB register  ***********/
#define SYSCTRL_RSTCTRLB_MSU0_RESET         ((uint32_t)0x00000001U)

/********************  Bit definition for SYSCTRL_CFG0 register  ***********/
#define SYSCTRL_CFG0_RXEV_EN                ((uint32_t)0x00000001U)
#define SYSCTRL_CFG0_FLASH_TYPE             ((uint32_t)0x00000002U)
#define SYSCTRL_CFG0_MSU1_FLASH_REQUEST     ((uint32_t)0x00000004U)
#define SYSCTRL_CFG0_MSU1_FLASH_GRANT       ((uint32_t)0x00000008U)

/********************  Bit definition for SYSCTRL_CFG1 register  ***********/
#define SYSCTRL_CFG1_REST_REAMP_BOOTROM     ((uint32_t)0x80000000U)
#define SYSCTRL_CFG1_REST_REAMP_OCRAM       ((uint32_t)0x80000001U)

/********************  Bit definition for SYSCTRL_PLLCTRL register  ***********/
#define SYSCTRL_PLLCTRL_OD_MASK          ((uint32_t)0x00000003U)
#define SYSCTRL_PLLCTRL_OD_POS           ((uint32_t)0U)
#define SYSCTRL_PLLCTRL_N_MASK           ((uint32_t)0x0000003CU)
#define SYSCTRL_PLLCTRL_N_POS            ((uint32_t)2U)
#define SYSCTRL_PLLCTRL_M_MASK           ((uint32_t)0x000FFFC0U)
#define SYSCTRL_PLLCTRL_M_POS            ((uint32_t)6U)
#define SYSCTRL_PLLCTRL_BP               ((uint32_t)0x00100000U)
#define SYSCTRL_PLLCTRL_BP_POS           ((uint32_t)20U)
#define SYSCTRL_PLLCTRL_PDRST            ((uint32_t)0x00200000U)
#define SYSCTRL_PLLCTRL_PDRST_POS        ((uint32_t)21U)
#define SYSCTRL_PLLCTRL_LOCKEN           ((uint32_t)0x00400000U)
#define SYSCTRL_PLLCTRL_LOCKEN_POS       ((uint32_t)22U)
#define SYSCTRL_PLLCTRL_LOCKDET          ((uint32_t)0x00800000U)
#define SYSCTRL_PLLCTRL_LOCKDET_POS      ((uint32_t)23U)

/********************  Bit definition for SYSCTRL_IPCGEN register  ***********/
#define SYSCTRL_IPCGEN_RAW      ((uint32_t)0x00000001U)
#define SYSCTRL_IPCGEN_ENABLE   ((uint32_t)0x00000002U)
#define SYSCTRL_IPCGEN_HEADER   ((uint32_t)0x5A5A0000U)

/********************  Bit definition for SYSCTRL_IPCCLEAR register  ***********/
#define SYSCTRL_IPCCLEAR_CLEAR        ((uint32_t)0x00000001U)
#define SYSCTRL_IPCCLEAR_PERIOD_MASK  ((uint32_t)0x000001FEU)
#define SYSCTRL_IPCCLEAR_HEADER       ((uint32_t)0xA5A50000U)

/********************  Bit definition for SYSCTRL_RTCCTRL register  ***********/
#define SYSCTRL_RTCCTRL_WR_MASK         ((uint32_t)0x00000001U)
#define SYSCTRL_RTCCTRL_ADDR_MASK       ((uint32_t)0x000003FEU)
#define SYSCTRL_RTCCTRL_ADDR_POS        ((uint32_t)1U)
#define SYSCTRL_RTCCTRL_PREA_MASK       ((uint32_t)0x0003FC00U)
#define SYSCTRL_RTCCTRL_PREA_POS        ((uint32_t)10U)
#define SYSCTRL_RTCCTRL_CLKDIV_MASK     ((uint32_t)0x007C0000U)
#define SYSCTRL_RTCCTRL_CLKDIV_POS      ((uint32_t)18U)
#define SYSCTRL_RTCCTRL_EN              ((uint32_t)0x00800000U)
#define SYSCTRL_RTCCTRL_GO              ((uint32_t)0x01000000U)
#define SYSCTRL_RTCCTRL_STOP            ((uint32_t)0x02000000U)
#define SYSCTRL_RTCCTRL_MSU1_RTCGRANT   ((uint32_t)0x04000000U)
#define SYSCTRL_RTCCTRL_MSU1_PD         ((uint32_t)0x08000000U)
#define SYSCTRL_RTCCTRL_BBU_PD          ((uint32_t)0x10000000U)

/******************************************************************************/
/*                                                                            */
/*                        TIMER                                               */
/*                                                                            */
/******************************************************************************/
/********************  Bit definition for TIMER_CONTROL register  *************/
#define TIMER_CONTROL_CNTMODE_MASK      ((uint32_t)0x00000001U)
#define TIMER_CONTROL_CNTMODE_POS       ((uint32_t)0U)
#define TIMER_CONTROL_CNTMODE_ONESHOT   ((uint32_t)0x00000001U)
#define TIMER_CONTROL_CNTMODE_WRAPPING  ((uint32_t)0x00000000U)
#define TIMER_CONTROL_SIZE_MASK         ((uint32_t)0x00000002U)
#define TIMER_CONTROL_SIZE_POS          ((uint32_t)1U)
#define TIMER_CONTROL_SIZE_32BIT        ((uint32_t)0x00000002U)
#define TIMER_CONTROL_SIZE_16BIT        ((uint32_t)0x00000000U)
#define TIMER_CONTROL_DIV_MASK          ((uint32_t)0x0000000CU)
#define TIMER_CONTROL_DIV_POS           ((uint32_t)2U)
#define TIMER_CONTROL_DIV1              ((uint32_t)0x00000000U)
#define TIMER_CONTROL_DIV16             ((uint32_t)0x00000004U)
#define TIMER_CONTROL_DIV256            ((uint32_t)0x00000008U)
#define TIMER_CONTROL_INT_EN            ((uint32_t)0x00000020U)
#define TIMER_CONTROL_MODE_MASK         ((uint32_t)0x00000040U)
#define TIMER_CONTROL_MODE_POS          ((uint32_t)0x00000040U)
#define TIMER_CONTROL_MODE_FREE_RUN     ((uint32_t)6U)
#define TIMER_CONTROL_MODE_PERIODIC     ((uint32_t)0x00000040U)
#define TIMER_CONTROL_EN                ((uint32_t)0x00000080U)
/********************  Bit definition for TIMER_INTCLR register  *************/
#define TIMER_INTCLR_COUNTFLAG          ((uint32_t)0x00000001U)
/********************  Bit definition for TIMER_RIS register  *************/
#define TIMER_RIS_COUNTFLAG             ((uint32_t)0x00000001U)

/******************************************************************************/
/*                                                                            */
/*                        WDT                                                 */
/*                                                                            */
/******************************************************************************/
/********************  Bit definition for WDT_CR register  *************/
#define WDT_CR_INTEN                       ((uint32_t)0x00000001U)
#define WDT_CR_RESEN                       ((uint32_t)0x00000002U)

/******************************************************************************/
/*                                                                            */
/*                        UART0&UART2                                         */
/*                                                                            */
/******************************************************************************/
/********************  Bit definition for UART_FR register  *************/
#define UART0_FR_BUSY                       ((uint32_t)0x00000008U)
#define UART0_FR_RXFE                       ((uint32_t)0x00000010U)
#define UART0_FR_TXFF                       ((uint32_t)0x00000020U)
#define UART0_FR_RXFF                       ((uint32_t)0x00000040U)
#define UART0_FR_TXFE                       ((uint32_t)0x00000080U)

/********************  Bit definition for UART_IBRD register  *************/
#define UART0_IBRD_MASK                  ((uint32_t)0x0000FFFFU)
#define UART0_IBRD_POS                   ((uint32_t)0U)

/********************  Bit definition for UART_FBRD register  *************/
#define UART0_FBRD_MASK                  ((uint32_t)0x0000003FU)
#define UART0_FBRD_POS                   ((uint32_t)0U)

/********************  Bit definition for UART_LCR register  *************/
#define UART0_LCR_SEND_BREAK_EN         0x01
#define UART0_LCR_SEND_BREAK_DIS        0x00
#define UART0_LCR_PARITY_ENABLE         0x02
#define UART0_LCR_PARITY_DIS            0x00
#define UART0_LCR_EVEN_PARITY_EN        0x04
#define UART0_LCR_ODD_PARITY_EN         0x00
#define UART0_LCR_TWO_STOP_BITS         0x08
#define UART0_LCR_ONE_STOP_BITS         0x00
#define UART0_LCR_FIFO_EN               0x10
#define UART0_LCR_FIFO_DIS              0x00
#define UART0_LCR_WORD_LEN_5BITS        0x00
#define UART0_LCR_WORD_LEN_6BITS        0x20
#define UART0_LCR_WORD_LEN_7BITS        0x40
#define UART0_LCR_WORD_LEN_8BITS        0x60
#define UART0_LCR_STICK_PARITY_EN       0x80
#define UART0_LCR_STICK_PARITY_DIS      0x00
#define UART0_LCR_WORD_MASK             ((uint32_t)0x00000060U)

/********************  Bit definition for UART_CR register  *************/
#define UART0_CR_EN                    ((uint32_t)0x00000001U)
#define UART0_CR_SIREN                 ((uint32_t)0x00000002U)
#define UART0_CR_SIRLP                 ((uint32_t)0x00000004U)
#define UART0_CR_LOOP_EN               ((uint32_t)0x00000080U)
#define UART0_CR_TX_EN                 ((uint32_t)0x00000100U)
#define UART0_CR_RX_EN                 ((uint32_t)0x00000200U)
#define UART0_CR_CTS_EN                ((uint32_t)0x00008000U)
#define UART0_CR_RTS_EN                ((uint32_t)0x00004000U)

/********************  Bit definition for UART_IFLS register  *************/
#define UART0_IFLS_TX_FIFO_TRIGGER_1_8_FULL 0x00
#define UART0_IFLS_TX_FIFO_TRIGGER_1_4_FULL 0x01
#define UART0_IFLS_TX_FIFO_TRIGGER_1_2_FULL 0x02
#define UART0_IFLS_TX_FIFO_TRIGGER_3_4_FULL 0x03
#define UART0_IFLS_TX_FIFO_TRIGGER_7_8_FULL 0x04
#define UART0_IFLS_RX_FIFO_TRIGGER_1_8_FULL 0x00
#define UART0_IFLS_RX_FIFO_TRIGGER_1_4_FULL 0x08
#define UART0_IFLS_RX_FIFO_TRIGGER_1_2_FULL 0x10
#define UART0_IFLS_RX_FIFO_TRIGGER_3_4_FULL 0x11
#define UART0_IFLS_RX_FIFO_TRIGGER_7_8_FULL 0x20

/********************  Bit definition for UART_IMSC register  *************/
#define UART0_IMSC_RIMIM_EN     0x01
#define UART0_IMSC_RIMIM_DIS    0x00
#define UART0_IMSC_CTSMIM_EN    0x02
#define UART0_IMSC_CTSMIM_DIS   0x00
#define UART0_IMSC_DCDMIM_EN    0x04
#define UART0_IMSC_DCDMIM_DIS   0x00
#define UART0_IMSC_DSRMIM_EN    0x08
#define UART0_IMSC_DSRMIM_DIS   0x00
#define UART0_IMSC_RXIM_EN      0x10
#define UART0_IMSC_RXIM_DIS     0x00
#define UART0_IMSC_TXIM_EN      0x20
#define UART0_IMSC_TXIM_DIS     0x00
#define UART0_IMSC_RTIM_EN      0x40
#define UART0_IMSC_RTIM_DIS     0x00
#define UART0_IMSC_FEIM_EN      0x80
#define UART0_IMSC_FEIM_DIS     0x00
#define UART0_IMSC_PEIM_EN      0x100
#define UART0_IMSC_PEIM_DIS     0x000
#define UART0_IMSC_BEIM_EN      0x200
#define UART0_IMSC_BEIM_DIS     0x000
#define UART0_IMSC_OEIM_EN      0x400
#define UART0_IMSC_OEIM_DIS     0x800

/********************  Bit definition for UART_MIS register  *************/
#define UART0_MIS_RIMMIS                ((uint32_t)0x00000001U)
#define UART0_MIS_CTSMMI                ((uint32_t)0x00000002U)
#define UART0_MIS_DCDMMIS               ((uint32_t)0x00000004U)
#define UART0_MIS_DSRMMIS               ((uint32_t)0x00000008U)
#define UART0_MIS_RXMIS                 ((uint32_t)0x00000010U)
#define UART0_MIS_TXMIS                 ((uint32_t)0x00000020U)
#define UART0_MIS_RTMIS                 ((uint32_t)0x00000040U)
#define UART0_MIS_FEMIS                 ((uint32_t)0x00000080U)
#define UART0_MIS_PEMIS                 ((uint32_t)0x00000100U)
#define UART0_MIS_BEMIS                 ((uint32_t)0x00000200U)
#define UART0_MIS_OEMIS                 ((uint32_t)0x00000300U)

/********************  Bit definition for UART_ICR register  *************/
#define UART0_ICR_CLEAR_ALL_INT     0xff
#define UART0_ICR_RIMI_CLEAR        0x01
#define UART0_ICR_CTSMI_CLEAR       0x02
#define UART0_ICR_DCDMI_CLEAR       0x04
#define UART0_ICR_DSRMI_CLEAR       0x08
#define UART0_ICR_RXI_CLEAR         0x10
#define UART0_ICR_TXI_CLEAR         0x20
#define UART0_ICR_RTI_CLEAR         0x40
#define UART0_ICR_FEI_CLEAR         0x80
#define UART0_ICR_PEI_CLEAR         0x100
#define UART0_ICR_BEI_CLEAR         0x200
#define UART0_ICR_OEI_CLEAR         0x400
#define UART0_ICR_RX_ERRO_INT_CLEAR (UART0_ICR_FEI_CLEAR|UART0_ICR_PEI_CLEAR|UART0_ICR_BEI_CLEAR|UART0_ICR_OEI_CLEAR)

/********************  Bit definition for UART_DMACR register  *************/
#define UART0_DMACR_RXEN                ((uint32_t)0x00000001U)
#define UART0_DMACR_TXEN                ((uint32_t)0x00000002U)

/******************************************************************************/
/*                                                                            */
/*                        UART1                                               */
/*                                                                            */
/******************************************************************************/
/********************  Bit definition for UART1_IER_DLM register  *************/
#define UART1_DLL_MASK      ((uint32_t)0x000000ffU)   //Divisor Latch LSB mask
#define UART1_DLL_POS       ((uint32_t)0x00000000U)   //Divisor Latch LSB pos

/********************  Bit definition for UART1_IER_DLM register  *************/
#define UART1_IER_ERDI_EN   ((uint32_t)0x00000001U)   //Enable Received Data Available Interrupt (ERDI)
#define UART1_IER_ERDI_DIS  ((uint32_t)0x00000000U)   //Disable EMSI
#define UART1_IER_ETI_EN    ((uint32_t)0x00000002U)   //Enable THR Empty Interrupt (ETI)
#define UART1_IER_ETI_DIS   ((uint32_t)0x00000000U)   //Disable ETI
#define UART1_IER_ERLSI_EN  ((uint32_t)0x00000004U)   //Enable Receive Line Status Interrupt (ERLSI)
#define UART1_IER_ERLSI_DIS ((uint32_t)0x00000000U)   //Disable ERLSI
#define UART1_IER_EMSI_EN   ((uint32_t)0x00000008U)   //Enable Modem Status Interrupt (EMSI)
#define UART1_IER_EMSI_DIS  ((uint32_t)0x00000000U)   //Disable EMSI
#define UART1_DLM_MASK      ((uint32_t)0x000000ffU)   //Divisor Latch MSB mask
#define UART1_DLM_POS       ((uint32_t)0x00000000U)   //Divisor Latch MSB pos

/********************  Bit definition for UART1_LCR register  ******************/
#define UART1_LCR_WORD_MASK               ((uint32_t)0x00000003U)
#define UART1_LCR_WORD_LEN_5_BITS         ((uint32_t)0x00000000U)
#define UART1_LCR_WORD_LEN_6_BITS         ((uint32_t)0x00000001U)
#define UART1_LCR_WORD_LEN_7_BITS         ((uint32_t)0x00000002U)
#define UART1_LCR_WORD_LEN_8_BITS         ((uint32_t)0x00000003U)
#define UART1_LCR_STOP_1_BIT              ((uint32_t)0x00000000U)
#define UART1_LCR_STOP_2_BIT              ((uint32_t)0x00000004U)
#define UART1_LCR_PARITY_EN               ((uint32_t)0x00000008U)
#define UART1_LCR_PARITY_DIS              ((uint32_t)0x00000000U)
#define UART1_LCR_EVEN_PARITY_EN          ((uint32_t)0x00000010U)
#define UART1_LCR_EVEN_PARITY_DIS         ((uint32_t)0x00000000U)
#define UART1_LCR_STICK_PARITY_EN         ((uint32_t)0x00000020U)
#define UART1_LCR_STICK_PARITY_DIS        ((uint32_t)0x00000000U)
#define UART1_LCR_BREAK_EN                ((uint32_t)0x00000040U)
#define UART1_LCR_BREAK_DIS               ((uint32_t)0x00000000U)
#define UART1_LCR_DIVISOR_ACCESS_EN       ((uint32_t)0x00000080U)
#define UART1_LCR_DIVISOR_ACCESS_DIS      ((uint32_t)0x00000000U)

/********************  Bit definition for UART1_LSR register  ******************/
#define UART1_FIFO_ERR_BIT      ((uint32_t)0x00000080)
#define UART1_TEMT_BIT          ((uint32_t)0x00000040)
#define UART1_THRE_BIT          ((uint32_t)0x00000020)
#define UART1_BREAK_RX_BIT      ((uint32_t)0x00000010)
#define UART1_FRAME_ERR_BIT     ((uint32_t)0x00000008)
#define UART1_PARITY_ERR_BIT    ((uint32_t)0x00000004)
#define UART1_OVERRUN_BIT       ((uint32_t)0x00000002)
#define UART1_DATA_RDY_BIT      ((uint32_t)0x00000001)

/********************  Bit definition for UART1_IIR_FCR register  ******************/
#define UART1_IIR_INTPRIO_MODEM_STAT        0x00
#define UART1_IIR_INTPRIO_NO_INT_PENDING    0x01
#define UART1_IIR_INTPRIO_ALL_DATA_SENT     0x02
#define UART1_IIR_INTPRIO_DATA_AVAILABLE    0x04
#define UART1_IIR_INTPRIO_LINE_STAT         0x06
#define UART1_IIR_INTPRIO_TIMEOUT           0x0c
#define UART1_IIR_INTPRIO_MASK              0x0f

#define UART1_FCR_FIFO_EN                               0x01
#define UART1_FCR_FIFO_DIS                              0x00
#define UART1_FCR_RX_FIFO_RESET                         0x02
#define UART1_FCR_TX_FIFO_RESET                         0x04
#define UART1_FCR_DMA_MODE1                             0x08
#define UART1_FCR_DMA_MODE0                             0x00
#define UART1_FCR_TX_TRIGGER_EMPTY_FIFO                 0x00
#define UART1_FCR_TX_TRIGGER_2CHAR                      0x10
#define UART1_FCR_TX_TRIGGER_1_4_FULL                   0x20
#define UART1_FCR_TX_TRIGGER_1_2_FULL                   0x30
#define UART1_FCR_RX_TRIGGER_1CHAR                      0x00
#define UART1_FCR_RX_TRIGGER_1_4_FULL                   0x40
#define UART1_FCR_RX_TRIGGER_1_2_FULL                   0x80
#define UART1_FCR_RX_TRIGGER_1_8_LESS                   0xC0
/**
  * @}
  */

/**
  * @}
  */

/** @addtogroup Exported_types
  * @{
  */
typedef enum
{
  RESET = 0U,
  SET = !RESET
} FlagStatus, ITStatus;

typedef enum
{
  DISABLE = 0U,
  ENABLE = !DISABLE
} FunctionalState;

#define IS_FUNCTIONAL_STATE(STATE) (((STATE) == DISABLE) || ((STATE) == ENABLE))

typedef enum
{
  ERROR = 0U,
  SUCCESS = !ERROR
} ErrorStatus;

/**
  * @}
  */


/**
  * @}
  */


extern uint32_t get_cpu_freq(void);
/**
 *  \brief      delay a time in milliseconds
 *  \param[in]  count: count in milliseconds
 *  \param[out] none
 *  \retval     none
 */
extern void delay_1ms(uint32_t count);

#define TUBE_PUTC(ch)            *(volatile uint32_t *)TUBE_BASE = ch
#define TUBE_EXIT()              TUBE_PUTC(4)

#endif //__K2101FM_MSU0_H
