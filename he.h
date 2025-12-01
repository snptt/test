//
//  he.h
//  test
//
//  Created by BoBo W on 2025/7/11.
//

#ifndef he_H
#define he_H
#include <string.h>
#include <cmph.h>
#include <openssl/evp.h>
#define FINGERPRINT_BITS 32
#define HASH_ALGORITHM EVP_sha256()
// 计算32位指纹
uint32_t compute_fingerprint(const char *key, size_t len) {
    EVP_MD_CTX *ctx = EVP_MD_CTX_new();
    if (!ctx) {
        fprintf(stderr, "EVP_MD_CTX_new failed\n");
        return 0;
    }
    
    unsigned char digest[EVP_MAX_MD_SIZE];
    unsigned int digest_len;
    
    // 初始化哈希上下文
    if (1 != EVP_DigestInit_ex(ctx, HASH_ALGORITHM, NULL)) {
        fprintf(stderr, "EVP_DigestInit_ex failed\n");
        EVP_MD_CTX_free(ctx);
        return 0;
    }
    
    // 更新哈希计算
    if (1 != EVP_DigestUpdate(ctx, key, len)) {
        fprintf(stderr, "EVP_DigestUpdate failed\n");
        EVP_MD_CTX_free(ctx);
        return 0;
    }
    
    // 完成哈希计算
    if (1 != EVP_DigestFinal_ex(ctx, digest, &digest_len)) {
        fprintf(stderr, "EVP_DigestFinal_ex failed\n");
        EVP_MD_CTX_free(ctx);
        return 0;
    }
    
    EVP_MD_CTX_free(ctx);
    
    // 取前4字节作为32位指纹
    return *(uint32_t*)digest;
}
//int32_t *dg(const char **o_wordlist, cmph_t *o_hash, char **wordlist, cmph_t *hash, uint32_t num){
//    int32_t *res = malloc(num*sizeof(int32_t));
//    int i=0;
//    while (i<num) {
//        cmph_uint32 h = cmph_search(o_hash, wordlist[i], (cmph_uint32) strlen(wordlist[i]));
//        if(strcmp(o_wordlist[h], wordlist[i])==0){
//            res[i] = h;
//            free(wordlist[i]);
//            wordlist[i] = NULL;
//        }else{
//            res[i] = -1;
//        }
//        i++;
//    }
//    return res;
//}
#endif
