#pragma once

#include "includes.hpp"

#include <openssl/evp.h>

std::vector<uint8_t> aes128EcbEncrypt(
    const std::vector<uint8_t>& plainBytes,
    const std::vector<uint8_t>& key
) {
    if (key.size() != 16)
        throw std::runtime_error("Key must be 16 bytes for AES-128");

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) throw std::runtime_error("EVP_CIPHER_CTX_new failed");

    auto throwError = [&ctx] (std::string msg) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error(msg);
    };

    if (EVP_EncryptInit_ex(ctx, EVP_aes_128_ecb(), nullptr, key.data(), nullptr) != 1)
        throwError("EncryptInit failed");

    // Disable padding if Cryptopals expects raw ECB
    EVP_CIPHER_CTX_set_padding(ctx, 0);

    if (plainBytes.size() % 16 != 0)
        throwError("ECB encrypt requires block-aligned input");
    std::vector<uint8_t> encryptedBytes(plainBytes.size() + 16);
    int out_len1 = 0;

    if (EVP_EncryptUpdate(
            ctx,
            encryptedBytes.data(),
            &out_len1,
            plainBytes.data(),
            plainBytes.size()
        ) != 1)
        throwError("EncryptUpdate failed");

    int out_len2 = 0;
    

    if (EVP_EncryptFinal_ex(ctx, encryptedBytes.data() + out_len1, &out_len2) != 1)
        throwError("EncryptFinal failed");

    encryptedBytes.resize(out_len1 + out_len2);
    EVP_CIPHER_CTX_free(ctx);

    return encryptedBytes;
}

std::vector<uint8_t> aes128EcbDecrypt(
    const std::vector<uint8_t>& encryptedBytes,
    const std::vector<uint8_t>& key
) {
    if (key.size() != 16)
        throw std::runtime_error("Key must be 16 bytes for AES-128");

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) throw std::runtime_error("EVP_CIPHER_CTX_new failed");

    auto throwError = [&ctx] (std::string msg) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error(msg);
    };

    if (EVP_DecryptInit_ex(ctx, EVP_aes_128_ecb(), nullptr, key.data(), nullptr) != 1)
        throwError("DecryptInit failed");

    // Disable padding if Cryptopals expects raw ECB
    EVP_CIPHER_CTX_set_padding(ctx, 0);

    std::cout << "aren't they insured?" << encryptedBytes.size() << std::endl;

    std::vector<uint8_t> decryptedBytes(encryptedBytes.size());
    int out_len1 = 0;

    if (encryptedBytes.size() % 16 != 0) throwError("ECB decrypt requires block-aligned input");

    if (EVP_DecryptUpdate(
            ctx,
            decryptedBytes.data(),
            &out_len1,
            encryptedBytes.data(),
            encryptedBytes.size()
        ) != 1)
        throwError("DecryptUpdate failed");

    int out_len2 = 0;
    if (EVP_DecryptFinal_ex(ctx, decryptedBytes.data() + out_len1, &out_len2) != 1)
        throwError("DecryptFinal failed");

    decryptedBytes.resize(out_len1 + out_len2);
    EVP_CIPHER_CTX_free(ctx);

    return decryptedBytes;
}