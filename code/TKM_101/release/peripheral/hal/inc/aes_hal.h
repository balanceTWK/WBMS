/**
 * @file         aes_hal.h
 * @brief        AES(Advanced Encryption Standard)
 * @version      v1.0
 * @author       ping.li (ping.li@taolink-tech.com)
 * @date         2022-10-24
 *
 * @copyright Copyright (c) 2022 Shanghai Taolink Technologies Co., Ltd  上海道生物联科技有限公司
 *
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author <th>Description
 * <tr><td>2022-10-24 <td>1.0     <td>liping <td>第一版
 * </table>
 */

#ifndef __TK8610_AES_H__
#define __TK8610_AES_H__

#include <stdbool.h>
#include "tk8610_msu1.h"

#ifdef __cplusplus
extern "C" {
#endif

/** AES处理模式 */
enum aes_encrypt_mode {
	AES_DECRYPTION = 0, /**< 执行数据解密。 */
	AES_ENCRYPTION,		/**< 执行数据加密。 */
};

/** AES 加密密钥大小。 */
enum aes_key_size {
	AES_KEY_SIZE_128 = 0, /**< AES 密钥大小为 128 位。 */
	AES_KEY_SIZE_192,	  /**< AES 密钥大小为 192 位。 */
	AES_KEY_SIZE_256,	  /**< AES 密钥大小为 256 位。 */
};

/** AES启动模式。 */
enum aes_start_mode {
	AES_MANUAL_START = 0, /**< 手动启动模式。 */
	AES_AUTO_START,		  /**< 自动启动模式。 */
	AES_IDATAR0_START,	  /**< AES_IDATAR0 access only Auto Mode. */
};

/** AES 密码块模式。 */
enum aes_opmode {
	AES_ECB_MODE = 0, /**< 电子密码本 (ECB). */
	AES_CBC_MODE,	  /**< 密码块链接 (CBC). */
	AES_OFB_MODE,	  /**< 输出反馈 (OFB). */
	AES_CFB_MODE,	  /**< 密文反馈 (CFB). */
	AES_CTR_MODE,	  /**< 计数器模式 (CTR). */
	AES_GCM_MODE,	  /**< 伽罗瓦计数器模式 (GCM).*/
};

/** AES密文反馈 (CFB) 数据大小 */
enum aes_cfb_size {
	AES_CFB_SIZE_128 = 0, /**< 密码反馈数据大小为 128 位。 */
	AES_CFB_SIZE_64,	  /**< 密码反馈数据大小为 64 位。 */
	AES_CFB_SIZE_32,	  /**< 密码反馈数据大小为 32 位。 */
	AES_CFB_SIZE_16,	  /**< 密码反馈数据大小为 16 位。 */
	AES_CFB_SIZE_8,		  /**< 密码反馈数据大小为 8 位。 */
};

/** AES中断源类型。 */
typedef enum aes_interrupt_source {
	/** 数据就绪中断。*/
	AES_INTERRUPT_DATA_READY = AES_IER_DATRDY,
	/** 未指定的寄存器访问检测中断。*/
	AES_INTERRUPT_UNSPECIFIED_REGISTER_ACCESS = AES_IER_URAD,
} aes_interrupt_source_t;

/** AES中断源数量。 */
#define AES_INTERRUPT_SOURCE_NUM 2

/** AES 中断回调函数类型。 */
typedef void (*aes_callback_t)(void);

/** AES 配置结构。 */
struct aes_config {
	/** AES数据处理模式 (加密或者解密)。 */
	enum aes_encrypt_mode encrypt_mode;
	/** AES密钥大小。 */
	enum aes_key_size key_size;
	/** 启动模式。 */
	enum aes_start_mode start_mode;
	/** AES密码操作模式。*/
	enum aes_opmode opmode;
	/** 密码反馈数据大小。 */
	enum aes_cfb_size cfb_size;
	/** 上次输出数据模式启用/禁用。 */
	bool lod;
	/** 伽罗瓦计数器模式 （GCM） 自动生成标签启用/禁用（仅限 SAM4C 设备）。 */
	bool gtag_en;
	/** 处理延迟参数。 */
	uint32_t processing_delay;
};

/**
 * \brief Perform an AES software reset.
 *
 * \param[out] p_aes Module hardware register base address pointer
 */
static __INLINE void aes_reset(AES_TypeDef *const p_aes)
{
	p_aes->AES_CR = AES_CR_SWRST;
}

/**
 * \brief Start a manual encryption/decryption process.
 *
 * \param[out] p_aes Module hardware register base address pointer
 */
static __INLINE void aes_start(AES_TypeDef *const p_aes)
{
	p_aes->AES_CR = AES_CR_START;
}

/**
 * \brief Get the AES interrupt status.
 *
 * \param[in]  p_aes Module hardware register base address pointer
 *
 * \return The AES interrupt status register contents.
 */
static __INLINE uint32_t aes_read_interrupt_status(AES_TypeDef *const p_aes)
{
	return p_aes->AES_ISR;
}

/**
 * \brief Enable an AES interrupt.
 *
 * \param[out]  p_aes Module hardware register base address pointer
 * \param[in] source \ref aes_interrupt_source "Interrupt source"
 */
static __INLINE void aes_enable_interrupt(AES_TypeDef *const p_aes, aes_interrupt_source_t source)
{
	p_aes->AES_IER = (uint32_t)source;
}

/**
 * \brief Disable an AES interrupt.
 *
 * \param[out]  p_aes Module hardware register base address pointer
 * \param[in]  source \ref aes_interrupt_source "Interrupt source"
 */
static __INLINE void aes_disable_interrupt(AES_TypeDef *const p_aes, aes_interrupt_source_t source)
{
	p_aes->AES_IDR = (uint32_t)source;
}

/**
 * \brief Get the AES interrupt mask status.
 *
 * \param[in]  p_aes Module hardware register base address pointer
 *
 * \return The AES interrupt mask contents.
 */
static __INLINE uint32_t aes_read_interrupt_mask(AES_TypeDef *const p_aes)
{
	return p_aes->AES_IMR;
}


/**
 * @brief        将 AES 配置结构初始化为默认值。
 *  将指定的 AES 配置结构初始化为一组已知的默认值。
 *
 *  默认配置如下：
 *  - Data encryption
 *  - 128-bit AES key size
 *  - 128-bit cipher feedback size
 *  - Manual start mode
 *  - Electronic Codebook (ECB) mode
 *  - Last output data mode is disabled
 *  - No extra delay
 * @param[in]    p_cfg: 指向 AES 配置结构的指针
 * @retval       none
 */
void aes_get_config_defaults(struct aes_config *const p_cfg);

/**
 * @brief        初始化 AES 模块。
 * @param[in]    p_aes: AES设备地址
 * @param[in]    p_cfg: 指向 AES 配置结构的指针
 * @retval       none
 */
void aes_init(AES_TypeDef *const p_aes, struct aes_config *const p_cfg);

/**
 * @brief        启用 AES 模块。
 * @retval       none
 */
void aes_enable(void);

/**
 * @brief        禁用 AES 模块。
 * @retval       none
 */
void aes_disable(void);

/**
 * @brief        配置 AES 模块。
 * @param[in]    p_aes: AES设备地址
 * @param[in]    p_cfg: 指向 AES 配置结构的指针
 * @retval       none
 */
void aes_set_config(AES_TypeDef *const p_aes, struct aes_config *const p_cfg);

/**
 * @brief        设置 AES 中断回调。
 * @param[in]    p_aes: AES设备地址
 * @param[in]    source: 中断源
 * @param[in]    callback: 中断回调函数指针
 * @param[in]    irq_level: 中断优先级
 * @retval       none
 */
void aes_set_callback(AES_TypeDef *const p_aes, aes_interrupt_source_t source,
					  aes_callback_t callback, uint8_t irq_level);

/**
 * @brief        写入 128/192/256 位加密密钥。
 * @param[in]    p_aes: AES设备地址
 * @param[in]    p_key: 指向 4/6/8 连续 32 位字的指针
 * @retval       none
 */
void aes_write_key(AES_TypeDef *const p_aes, const uint32_t *p_key);

/**
 * @brief        写入初始化向量（CBC, CFB, OFB, CTR & GCM 密码模式）。
 * @param[in]    p_aes: AES设备地址
 * @param[in]    p_vector: 指向四个连续的字的指针
 * @retval       none
 */
void aes_write_initvector(AES_TypeDef *const p_aes, const uint32_t *p_vector);

/**
 * @brief        写入输入数据（四个连续的 32 位字）。
 * @param[in]    p_aes: AES设备地址
 * @param[in]    p_input_data_buffer: 指向输入数据缓冲区的指针
 * @retval       none
 */
void aes_write_input_data(AES_TypeDef *const p_aes, const uint32_t *p_input_data_buffer);

/**
 * @brief        读取输出数据。
 * 保存已处理数据的数据缓冲区必须足够大，以容纳四个连续的字。
 * @param[in]    p_aes: AES设备地址
 * @param[in]    p_output_data_buffer: 指向输出缓冲区的指针
 * @retval       none
 */
void aes_read_output_data(AES_TypeDef *const p_aes, uint32_t *p_output_data_buffer);

#ifdef __cplusplus
}
#endif

#endif /* __TK8610_AES_H__ */
