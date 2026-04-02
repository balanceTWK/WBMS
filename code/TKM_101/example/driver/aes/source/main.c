/**
 * @file         main.c
 * @brief        aes example.
 * @version      v0.1
 * @author       jack.lee (jack.lee@taolink-tech.com)
 * @date         2023-06-20
 * 
 * @copyright Copyright (c) 2023 Shanghai Taolink Technologies Co., Ltd, All Rights Reserved.
 * 
 * Change Logs:
 * Date               Author          Notes
 * 2023-06-20         jack.lee        first implementation
 */
#include <stdio.h>
#include <string.h>

#include "tk86xx_mid.h"
#include "tk_delay.h"
#include "tk_printf.h"
#include "uart_hal.h"
#include "aes_hal.h"
#include "eclic_hal.h"

#define MS_UART                 UART1

#define AES_EXAMPLE_REFBUF_SIZE 4

static void aes_callback(void);

/**
 * \name sample data from NIST-800-38A appendix F
 */
/* @{ */
/* clang-format off */
/** Reference plain data. */
uint32_t ref_plain_text[AES_EXAMPLE_REFBUF_SIZE] =
{
    0xe2bec16b, 0x969f402e, 0x117e3de9, 0x2a179373
};

/** Reference ECB cipher data. */
uint32_t ref_cipher_text_ecb[AES_EXAMPLE_REFBUF_SIZE] =
{
    0xb47bd73a, 0x60367a0d, 0xf3ca9ea8,0x97ef6624
};

/** Reference CBC cipher data. */
uint32_t ref_cipher_text_cbc[AES_EXAMPLE_REFBUF_SIZE] =
{
    0xacab4976, 0x46b21981, 0x9b8ee9ce,0x7d19e912
};

/** Reference CFB128 cipher data. */
uint32_t ref_cipher_text_cfb128[AES_EXAMPLE_REFBUF_SIZE] =
{
    0x2ed93f3b, 0x20ad2db7, 0xf8493433,0x4afb3ce8
};

/** Reference OFB cipher data. */
uint32_t ref_cipher_text_ofb[AES_EXAMPLE_REFBUF_SIZE] =
{
    0x2ed93f3b, 0x20ad2db7, 0xf8493433,0x4afb3ce8
};

/** Reference CTR cipher data. */
uint32_t ref_cipher_text_ctr[AES_EXAMPLE_REFBUF_SIZE] =
{
    0x91614d87, 0x26e320b6, 0x6468ef1b,0xceb60d99
};

/** Cipher 128 bits key array. */
const uint32_t key128[4] = {0x16157e2b, 0xa6d2ae28, 0x8815f7ab, 0x3c4fcf09};
/** Cipher 192 bits key array. */
const uint32_t key192[6] =
{
    0x16157e2b, 0xa6d2ae28, 0x8815f7ab, 0x3c4fcf09, 0x16157e2b, 0xa6d2ae28,
};
/** Cipher 256 bits key array. */
const uint32_t key256[8] =
{
    0x16157e2b, 0xa6d2ae28, 0x8815f7ab, 0x3c4fcf09,
    0x16157e2b, 0xa6d2ae28, 0x8815f7ab, 0x3c4fcf09
};

/** Init vector array for ECB, CBC, CFB128 and OFB mode. */
const uint32_t init_vector[4] = {0x03020100, 0x07060504, 0x0b0a0908, 0x0f0e0d0c};

/** Init vector array for CTR mode. */
const uint32_t init_vector_ctr[4] = {0xf3f2f1f0, 0xf7f6f5f4, 0xfbfaf9f8, 0xfffefdfc};
/* clang-format on */

/* Output data array */
static uint32_t output_data[AES_EXAMPLE_REFBUF_SIZE];

/* State indicate */
volatile bool state = false;

/** AES configuration */
struct aes_config g_aes_cfg;

uint32_t key_size_table[] = {128, 192, 256};
/**
 * \brief ECB mode encryption and decryption test.
 */
static void ecb_mode_test(enum aes_key_size key_size, const uint32_t *key)
{
    tk_printf("\r\n-----------------------------------\r\n");
    tk_printf("- %dbit cryptographic key\r\n", key_size_table[key_size]);
    tk_printf("- ECB cipher mode\r\n");
    tk_printf("- Auto start mode\r\n");
    tk_printf("- input of 4 32bit words\r\n");
    tk_printf("-----------------------------------\r\n");

    state = false;

    /* Configure the AES. */
    g_aes_cfg.encrypt_mode = AES_ENCRYPTION;
    g_aes_cfg.key_size     = key_size;
    g_aes_cfg.start_mode   = AES_AUTO_START;
    g_aes_cfg.opmode       = AES_ECB_MODE;
    g_aes_cfg.cfb_size     = AES_CFB_SIZE_128;
    g_aes_cfg.lod          = false;
    aes_set_config(AES, &g_aes_cfg);

    /* Set the cryptographic key. */
    aes_write_key(AES, key);

    /* The initialization vector is not used by the ECB cipher mode. */

    /* Write the data to be ciphered to the input data registers. */
    aes_write_input_data(AES, ref_plain_text);

    /* Wait for the end of the encryption process. */
    while (false == state) {}

    //    if ((ref_cipher_text_ecb[0] != output_data[0]) ||
    //            (ref_cipher_text_ecb[1] != output_data[1]) ||
    //            (ref_cipher_text_ecb[2] != output_data[2]) ||
    //            (ref_cipher_text_ecb[3] != output_data[3])) {
    //        tk_printf("\r\nFAILED\r\n");
    //    } else {
    //        tk_printf("\r\nSUCCESS\r\n");
    //    }

    tk_printf("\r\n-----------------------------------\r\n");
    tk_printf("- %dbit cryptographic key\r\n", key_size_table[key_size]);
    tk_printf("- ECB decipher mode\r\n");
    tk_printf("- Auto start mode\r\n");
    tk_printf("- input of 4 32bit words\r\n");
    tk_printf("-----------------------------------\r\n");

    state = false;

    /* Configure the AES. */
    g_aes_cfg.encrypt_mode = AES_DECRYPTION;
    g_aes_cfg.key_size     = key_size;
    g_aes_cfg.start_mode   = AES_AUTO_START;
    g_aes_cfg.opmode       = AES_ECB_MODE;
    g_aes_cfg.cfb_size     = AES_CFB_SIZE_128;
    g_aes_cfg.lod          = false;
    aes_set_config(AES, &g_aes_cfg);

    /* Set the cryptographic key. */
    aes_write_key(AES, key);

    /* The initialization vector is not used by the ECB cipher mode. */

    /* Write the data to be deciphered to the input data registers. */
    aes_write_input_data(AES, output_data);

    /* Wait for the end of the decryption process. */
    while (false == state) {}

    /* check the result. */
    if ((ref_plain_text[0] != output_data[0]) || (ref_plain_text[1] != output_data[1])
        || (ref_plain_text[2] != output_data[2]) || (ref_plain_text[3] != output_data[3]))
    {
        tk_printf("\r\nFAILED\r\n");
    }
    else
    {
        tk_printf("\r\nSUCCESS\r\n");
    }
}

/**
 * \brief CBC mode encryption and decryption test.
 */
static void cbc_mode_test(enum aes_key_size key_size, const uint32_t *key)
{
    tk_printf("\r\n-----------------------------------\r\n");
    tk_printf("- %dbit cryptographic key\r\n", key_size_table[key_size]);
    tk_printf("- CBC cipher mode\r\n");
    tk_printf("- Auto start mode\r\n");
    tk_printf("- input of 4 32bit words\r\n");
    tk_printf("-----------------------------------\r\n");

    state = false;

    /* Configure the AES. */
    g_aes_cfg.encrypt_mode = AES_ENCRYPTION;
    g_aes_cfg.key_size     = key_size;
    g_aes_cfg.start_mode   = AES_AUTO_START;
    g_aes_cfg.opmode       = AES_CBC_MODE;
    g_aes_cfg.cfb_size     = AES_CFB_SIZE_128;
    g_aes_cfg.lod          = false;
    aes_set_config(AES, &g_aes_cfg);

    /* Set the cryptographic key. */
    aes_write_key(AES, key);

    /* Set the initialization vector. */
    aes_write_initvector(AES, init_vector);

    /* Write the data to be ciphered to the input data registers. */
    aes_write_input_data(AES, ref_plain_text);

    /* Wait for the end of the encryption process. */
    while (false == state) {}

    //    if ((ref_cipher_text_cbc[0] != output_data[0]) ||
    //            (ref_cipher_text_cbc[1] != output_data[1]) ||
    //            (ref_cipher_text_cbc[2] != output_data[2]) ||
    //            (ref_cipher_text_cbc[3] != output_data[3])) {
    //        tk_printf("\r\nFAILED\r\n");
    //    } else {
    //        tk_printf("\r\nSUCCESS\r\n");
    //    }

    tk_printf("\r\n-----------------------------------\r\n");
    tk_printf("- %dbit cryptographic key\r\n", key_size_table[key_size]);
    tk_printf("- CBC decipher mode\r\n");
    tk_printf("- Auto start mode\r\n");
    tk_printf("- input of 4 32bit words\r\n");
    tk_printf("-----------------------------------\r\n");

    state = false;

    /* Configure the AES. */
    g_aes_cfg.encrypt_mode = AES_DECRYPTION;
    g_aes_cfg.key_size     = key_size;
    g_aes_cfg.start_mode   = AES_AUTO_START;
    g_aes_cfg.opmode       = AES_CBC_MODE;
    g_aes_cfg.cfb_size     = AES_CFB_SIZE_128;
    g_aes_cfg.lod          = false;
    aes_set_config(AES, &g_aes_cfg);

    /* Set the cryptographic key. */
    aes_write_key(AES, key);

    /* Set the initialization vector. */
    aes_write_initvector(AES, init_vector);

    /* Write the data to be deciphered to the input data registers. */
    aes_write_input_data(AES, output_data);

    /* Wait for the end of the decryption process. */
    while (false == state) {}

    if ((ref_plain_text[0] != output_data[0]) || (ref_plain_text[1] != output_data[1])
        || (ref_plain_text[2] != output_data[2]) || (ref_plain_text[3] != output_data[3]))
    {
        tk_printf("\r\nFAILED\r\n");
    }
    else
    {
        tk_printf("\r\nSUCCESS\r\n");
    }
}

/**
 * \brief CFB128 mode encryption and decryption test.
 */
static void cfb128_mode_test(enum aes_key_size key_size, const uint32_t *key)
{
    tk_printf("\r\n-----------------------------------\r\n");
    tk_printf("- %dbit cryptographic key\r\n", key_size_table[key_size]);
    tk_printf("- CFB128 cipher mode\r\n");
    tk_printf("- Auto start mode\r\n");
    tk_printf("- input of 4 32bit words\r\n");
    tk_printf("-----------------------------------\r\n");

    state = false;

    /* Configure the AES. */
    g_aes_cfg.encrypt_mode = AES_ENCRYPTION;
    g_aes_cfg.key_size     = key_size;
    g_aes_cfg.start_mode   = AES_AUTO_START;
    g_aes_cfg.opmode       = AES_CFB_MODE;
    g_aes_cfg.cfb_size     = AES_CFB_SIZE_128;
    g_aes_cfg.lod          = false;
    aes_set_config(AES, &g_aes_cfg);

    /* Set the cryptographic key. */
    aes_write_key(AES, key);

    /* Set the initialization vector. */
    aes_write_initvector(AES, init_vector);

    /* Write the data to be ciphered to the input data registers. */
    aes_write_input_data(AES, ref_plain_text);

    /* Wait for the end of the encryption process. */
    while (false == state) {}

    /* check the result. */
    //    if ((ref_cipher_text_cfb128[0] != output_data[0]) ||
    //            (ref_cipher_text_cfb128[1] != output_data[1]) ||
    //            (ref_cipher_text_cfb128[2] != output_data[2]) ||
    //            (ref_cipher_text_cfb128[3] != output_data[3])) {
    //        tk_printf("\r\nFAILED\r\n");
    //    } else {
    //        tk_printf("\r\nSUCCESS\r\n");
    //    }

    tk_printf("\r\n-----------------------------------\r\n");
    tk_printf("- %dbit cryptographic key\r\n", key_size_table[key_size]);
    tk_printf("- CFB128 decipher mode\r\n");
    tk_printf("- Auto start mode\r\n");
    tk_printf("- input of 4 32bit words\r\n");
    tk_printf("-----------------------------------\r\n");

    state = false;

    /* Configure the AES. */
    g_aes_cfg.encrypt_mode = AES_DECRYPTION;
    g_aes_cfg.key_size     = key_size;
    g_aes_cfg.start_mode   = AES_AUTO_START;
    g_aes_cfg.opmode       = AES_CFB_MODE;
    g_aes_cfg.cfb_size     = AES_CFB_SIZE_128;
    g_aes_cfg.lod          = false;
    aes_set_config(AES, &g_aes_cfg);

    /* Set the cryptographic key. */
    aes_write_key(AES, key);

    /* Set the initialization vector. */
    aes_write_initvector(AES, init_vector);

    /* Write the data to be deciphered to the input data registers. */
    aes_write_input_data(AES, output_data);

    /* Wait for the end of the decryption process. */
    while (false == state) {}

    /* check the result. */
    if ((ref_plain_text[0] != output_data[0]) || (ref_plain_text[1] != output_data[1])
        || (ref_plain_text[2] != output_data[2]) || (ref_plain_text[3] != output_data[3]))
    {
        tk_printf("\r\nFAILED\r\n");
    }
    else
    {
        tk_printf("\r\nSUCCESS\r\n");
    }
}

/**
 * \brief OFB mode encryption and decryption test.
 */
static void ofb_mode_test(enum aes_key_size key_size, const uint32_t *key)
{
    tk_printf("\r\n-----------------------------------\r\n");
    tk_printf("- %dbit cryptographic key\r\n", key_size_table[key_size]);
    tk_printf("- OFB cipher mode\r\n");
    tk_printf("- Auto start mode\r\n");
    tk_printf("- input of 4 32bit words\r\n");
    tk_printf("-----------------------------------\r\n");

    state = false;

    /* Configure the AES. */
    g_aes_cfg.encrypt_mode = AES_ENCRYPTION;
    g_aes_cfg.key_size     = key_size;
    g_aes_cfg.start_mode   = AES_AUTO_START;
    g_aes_cfg.opmode       = AES_OFB_MODE;
    g_aes_cfg.cfb_size     = AES_CFB_SIZE_128;
    g_aes_cfg.lod          = false;
    aes_set_config(AES, &g_aes_cfg);

    /* Set the cryptographic key. */
    aes_write_key(AES, key);

    /* Set the initialization vector. */
    aes_write_initvector(AES, init_vector);

    /* Write the data to be ciphered to the input data registers. */
    aes_write_input_data(AES, ref_plain_text);

    /* Wait for the end of the encryption process. */
    while (false == state) {}

    /* check the result. */
    //    if ((ref_cipher_text_ofb[0] != output_data[0]) ||
    //            (ref_cipher_text_ofb[1] != output_data[1]) ||
    //            (ref_cipher_text_ofb[2] != output_data[2]) ||
    //            (ref_cipher_text_ofb[3] != output_data[3])) {
    //        tk_printf("\r\nFAILED\r\n");
    //    } else {
    //        tk_printf("\r\nSUCCESS\r\n");
    //    }

    tk_printf("\r\n-----------------------------------\r\n");
    tk_printf("- %dbit cryptographic key\r\n", key_size_table[key_size]);
    tk_printf("- OFB decipher mode\r\n");
    tk_printf("- Auto start mode\r\n");
    tk_printf("- input of 4 32bit words\r\n");
    tk_printf("-----------------------------------\r\n");

    state = false;

    /* Configure the AES. */
    g_aes_cfg.encrypt_mode = AES_DECRYPTION;
    g_aes_cfg.key_size     = key_size;
    g_aes_cfg.start_mode   = AES_AUTO_START;
    g_aes_cfg.opmode       = AES_OFB_MODE;
    g_aes_cfg.cfb_size     = AES_CFB_SIZE_128;
    g_aes_cfg.lod          = false;
    aes_set_config(AES, &g_aes_cfg);

    /* Set the cryptographic key. */
    aes_write_key(AES, key);

    /* Set the initialization vector. */
    aes_write_initvector(AES, init_vector);

    /* Write the data to be deciphered to the input data registers. */
    aes_write_input_data(AES, output_data);

    /* Wait for the end of the decryption process. */
    while (false == state) {}

    /* check the result. */
    if ((ref_plain_text[0] != output_data[0]) || (ref_plain_text[1] != output_data[1])
        || (ref_plain_text[2] != output_data[2]) || (ref_plain_text[3] != output_data[3]))
    {
        tk_printf("\r\nFAILED\r\n");
    }
    else
    {
        tk_printf("\r\nSUCCESS\r\n");
    }
}

/**
 * \brief CTR mode encryption and decryption test.
 */
static void ctr_mode_test(enum aes_key_size key_size, const uint32_t *key)
{
    tk_printf("\r\n-----------------------------------\r\n");
    tk_printf("- %dbit cryptographic key\r\n", key_size_table[key_size]);
    tk_printf("- CTR cipher mode\r\n");
    tk_printf("- Auto start mode\r\n");
    tk_printf("- input of 4 32bit words\r\n");
    tk_printf("-----------------------------------\r\n");

    state = false;

    /* Configure the AES. */
    g_aes_cfg.encrypt_mode = AES_ENCRYPTION;
    g_aes_cfg.key_size     = key_size;
    g_aes_cfg.start_mode   = AES_AUTO_START;
    g_aes_cfg.opmode       = AES_CTR_MODE;
    g_aes_cfg.cfb_size     = AES_CFB_SIZE_128;
    g_aes_cfg.lod          = false;
    aes_set_config(AES, &g_aes_cfg);

    /* Set the cryptographic key. */
    aes_write_key(AES, key);

    /* Set the initialization vector. */
    aes_write_initvector(AES, init_vector_ctr);

    /* Write the data to be ciphered to the input data registers. */
    aes_write_input_data(AES, ref_plain_text);

    /* Wait for the end of the encryption process. */
    while (false == state) {}

    /* check the result. */
    //    if ((ref_cipher_text_ctr[0] != output_data[0]) ||
    //            (ref_cipher_text_ctr[1] != output_data[1]) ||
    //            (ref_cipher_text_ctr[2] != output_data[2]) ||
    //            (ref_cipher_text_ctr[3] != output_data[3])) {
    //        tk_printf("\r\nFAILED\r\n");
    //    } else {
    //        tk_printf("\r\nSUCCESS\r\n");
    //    }

    tk_printf("\r\n-----------------------------------\r\n");
    tk_printf("- %dbit cryptographic key\r\n", key_size_table[key_size]);
    tk_printf("- CTR decipher mode\r\n");
    tk_printf("- Auto start mode\r\n");
    tk_printf("- input of 4 32bit words\r\n");
    tk_printf("-----------------------------------\r\n");

    state = false;

    /* Configure the AES. */
    g_aes_cfg.encrypt_mode = AES_DECRYPTION;
    g_aes_cfg.key_size     = key_size;
    g_aes_cfg.start_mode   = AES_AUTO_START;
    g_aes_cfg.opmode       = AES_CTR_MODE;
    g_aes_cfg.cfb_size     = AES_CFB_SIZE_128;
    g_aes_cfg.lod          = false;
    aes_set_config(AES, &g_aes_cfg);

    /* Set the cryptographic key. */
    aes_write_key(AES, key);

    /* Set the initialization vector. */
    aes_write_initvector(AES, init_vector_ctr);

    /* Write the data to be deciphered to the input data registers. */
    aes_write_input_data(AES, output_data);

    /* Wait for the end of the decryption process. */
    while (false == state) {}

    /* check the result. */
    if ((ref_plain_text[0] != output_data[0]) || (ref_plain_text[1] != output_data[1])
        || (ref_plain_text[2] != output_data[2]) || (ref_plain_text[3] != output_data[3]))
    {
        tk_printf("\r\nFAILED\r\n");
    }
    else
    {
        tk_printf("\r\nSUCCESS\r\n");
    }
}

/**
 * @brief        main function
 * @param[in]    none
 * @return       int
 */
int main(void)
{
    sysctrl_sysclk_select(SYSCLK_OSC32M);

    // set GPIO Multiplex Function
    if ((uint32_t)MS_UART == (uint32_t)UART1)
    {
        sysctrl_gpiomux_set(GPIO_A6, IO_UART1_RXD);
        sysctrl_gpiomux_set(GPIO_A7, IO_UART1_TXD);
    }

    uart_config_t config;
    config.baud_rate   = BAUD_RATE_115200;
    config.word_length = DATA_BITS_8;
    config.stop_bits   = STOP_BITS_1;
    config.parity      = PARITY_NONE;

    uart_init(MS_UART, config);
    /* Output example information */
    tk_printf("-- Aes Example --\r\n");
    tk_printf("-- Compiled: %s %s --\n\r", __DATE__, __TIME__);

    /* Enable the AES module. */
    aes_get_config_defaults(&g_aes_cfg);
    aes_init(AES, &g_aes_cfg);
    aes_enable();

    /* Enable AES interrupt. */
    aes_set_callback(AES, AES_INTERRUPT_DATA_READY, aes_callback, 1);

    eclic_global_interrupt_enable();

    // 128
    ecb_mode_test(AES_KEY_SIZE_128, key128);
    cbc_mode_test(AES_KEY_SIZE_128, key128);
    cfb128_mode_test(AES_KEY_SIZE_128, key128);
    ofb_mode_test(AES_KEY_SIZE_128, key128);
    ctr_mode_test(AES_KEY_SIZE_128, key128);
    // 256
    ecb_mode_test(AES_KEY_SIZE_192, key192);
    cbc_mode_test(AES_KEY_SIZE_192, key192);
    cfb128_mode_test(AES_KEY_SIZE_192, key192);
    ofb_mode_test(AES_KEY_SIZE_192, key192);
    ctr_mode_test(AES_KEY_SIZE_192, key192);
    // 512
    ecb_mode_test(AES_KEY_SIZE_256, key256);
    cbc_mode_test(AES_KEY_SIZE_256, key256);
    cfb128_mode_test(AES_KEY_SIZE_256, key256);
    ofb_mode_test(AES_KEY_SIZE_256, key256);
    ctr_mode_test(AES_KEY_SIZE_256, key256);

    eclic_global_interrupt_disable();

    while (1) {}
}

/**
 * @brief The AES interrupt call back function.
 */
static void aes_callback(void)
{
    /* Read the output. */
    aes_read_output_data(AES, output_data);
    tk_printf("\r\n");
    for(int i=0; i<sizeof(output_data)/sizeof(output_data[0]); i++)
    {
    	tk_printf("%08x ", output_data[i]);
    }
    tk_printf("\r\n");
    state = true;
}
