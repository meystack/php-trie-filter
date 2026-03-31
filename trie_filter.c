/*
  +----------------------------------------------------------------------+
  | PHP Version 8                                                        |
  +----------------------------------------------------------------------+
  | Copyright (c) 1997-2025 The PHP Group                                |
  +----------------------------------------------------------------------+
  | This source file is subject to version 3.01 of the PHP license,      |
  | that is bundled with this package in the file LICENSE, and is        |
  | available through the world-wide-web at the following url:           |
  | http://www.php.net/license/3_01.txt                                  |
  | If you did not receive a copy of the PHP license and are unable to   |
  | obtain it through the world-wide-web, please send a note to          |
  | license@php.net so we can mail you a copy immediately.               |
  +----------------------------------------------------------------------+
  | Author:  Lijun Wu    <wulijun01234@gmail.com>   
  | fixed: coolsec|
  | Updated for PHP 8.1+ by Claude                                       |
  +----------------------------------------------------------------------+
*/

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "php.h"
#include "php_ini.h"
#include "ext/standard/info.h"
#include "php_trie_filter.h"
#include <datrie/trie.h>
#include <datrie/alpha-map.h>

/* {{{ arginfo */
ZEND_BEGIN_ARG_INFO_EX(arginfo_trie_filter_load, 0, 0, 1)
    ZEND_ARG_TYPE_INFO(0, dict_file_path, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_trie_filter_new, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_trie_filter_store, 0, 0, 2)
    ZEND_ARG_TYPE_INFO(0, trie_tree, IS_RESOURCE, 0)
    ZEND_ARG_TYPE_INFO(0, keyword, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_trie_filter_delete, 0, 0, 2)
    ZEND_ARG_TYPE_INFO(0, trie_tree, IS_RESOURCE, 0)
    ZEND_ARG_TYPE_INFO(0, keyword, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_trie_filter_save, 0, 0, 2)
    ZEND_ARG_TYPE_INFO(0, trie_tree, IS_RESOURCE, 0)
    ZEND_ARG_TYPE_INFO(0, dict_path, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_trie_filter_search, 0, 0, 2)
    ZEND_ARG_TYPE_INFO(0, trie_tree, IS_RESOURCE, 0)
    ZEND_ARG_TYPE_INFO(0, content, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_trie_filter_search_all, 0, 0, 2)
    ZEND_ARG_TYPE_INFO(0, trie_tree, IS_RESOURCE, 0)
    ZEND_ARG_TYPE_INFO(0, content, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_trie_filter_free, 0, 0, 1)
    ZEND_ARG_TYPE_INFO(0, trie_tree, IS_RESOURCE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_trie_filter_read, 0, 0, 1)
    ZEND_ARG_TYPE_INFO(0, dict_bin, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_trie_filter_write, 0, 0, 1)
    ZEND_ARG_TYPE_INFO(0, trie_tree, IS_RESOURCE, 0)
ZEND_END_ARG_INFO()
/* }}} */

/* True global resources */
static int le_trie_filter;

/* {{{ trie_filter_functions[]
 */
static zend_function_entry trie_filter_functions[] = {
    PHP_FE(trie_filter_load, arginfo_trie_filter_load)
    PHP_FE(trie_filter_new, arginfo_trie_filter_new)
    PHP_FE(trie_filter_store, arginfo_trie_filter_store)
    PHP_FE(trie_filter_save, arginfo_trie_filter_save)
    PHP_FE(trie_filter_search, arginfo_trie_filter_search)
    PHP_FE(trie_filter_search_all, arginfo_trie_filter_search_all)
    PHP_FE(trie_filter_free, arginfo_trie_filter_free)
    PHP_FE(trie_filter_read, arginfo_trie_filter_read)
    PHP_FE(trie_filter_write, arginfo_trie_filter_write)
    PHP_FE(trie_filter_delete, arginfo_trie_filter_delete)
    PHP_FE_END
};
/* }}} */

/* {{{ trie_filter_module_entry
 */
zend_module_entry trie_filter_module_entry = {
    STANDARD_MODULE_HEADER,
    "trie_filter",
    trie_filter_functions,
    PHP_MINIT(trie_filter),
    PHP_MSHUTDOWN(trie_filter),
    NULL,               /* PHP_RINIT */
    NULL,               /* PHP_RSHUTDOWN */
    PHP_MINFO(trie_filter),
    "1.0",
    STANDARD_MODULE_PROPERTIES
};
/* }}} */

#ifdef COMPILE_DL_TRIE_FILTER
ZEND_GET_MODULE(trie_filter)
#endif

/* {{{ Resource destructor */
static void php_trie_filter_dtor(zend_resource *rsrc)
{
    Trie *trie = (Trie *)rsrc->ptr;
    if (trie) {
        trie_free(trie);
    }
}
/* }}} */

/* {{{ PHP_MINIT_FUNCTION
 */
PHP_MINIT_FUNCTION(trie_filter)
{
    le_trie_filter = zend_register_list_destructors_ex(
        php_trie_filter_dtor, NULL, PHP_TRIE_FILTER_RES_NAME, module_number);
    return SUCCESS;
}
/* }}} */

/* {{{ PHP_MSHUTDOWN_FUNCTION
 */
PHP_MSHUTDOWN_FUNCTION(trie_filter)
{
    return SUCCESS;
}
/* }}} */

/* {{{ PHP_MINFO_FUNCTION
 */
PHP_MINFO_FUNCTION(trie_filter)
{
    php_info_print_table_start();
    php_info_print_table_header(2, "trie_filter support", "enabled");
    php_info_print_table_end();
}
/* }}} */

/* {{{ proto resource trie_filter_load(string dict_file_path)
 */
PHP_FUNCTION(trie_filter_load)
{
    char *path;
    size_t path_len;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STRING(path, path_len)
    ZEND_PARSE_PARAMETERS_END();

    Trie *trie = trie_new_from_file(path);
    if (!trie) {
        php_error_docref(NULL, E_WARNING, "Unable to load %s", path);
        RETURN_NULL();
    }

    RETURN_RES(zend_register_resource(trie, le_trie_filter));
}
/* }}} */

/* {{{ proto resource trie_filter_new()
 */
PHP_FUNCTION(trie_filter_new)
{
    AlphaMap *alpha_map = alpha_map_new();
    if (!alpha_map) {
        RETURN_NULL();
    }

    if (alpha_map_add_range(alpha_map, 0x00, 0xff) != 0) {
        alpha_map_free(alpha_map);
        RETURN_NULL();
    }

    Trie *trie = trie_new(alpha_map);
    alpha_map_free(alpha_map);

    if (!trie) {
        RETURN_NULL();
    }

    RETURN_RES(zend_register_resource(trie, le_trie_filter));
}
/* }}} */

/* {{{ proto bool trie_filter_store(resource trie_tree, string keyword)
 */
PHP_FUNCTION(trie_filter_store)
{
    zval *trie_resource;
    char *keyword;
    size_t keyword_len;

    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_RESOURCE(trie_resource)
        Z_PARAM_STRING(keyword, keyword_len)
    ZEND_PARSE_PARAMETERS_END();

    if (keyword_len < 1 || keyword_len > KEYWORD_MAX_LEN) {
        php_error_docref(NULL, E_WARNING,
            "keyword length must be in [1, %d] bytes", KEYWORD_MAX_LEN);
        RETURN_FALSE;
    }

    Trie *trie = zend_fetch_resource(Z_RES_P(trie_resource),
        PHP_TRIE_FILTER_RES_NAME, le_trie_filter);
    if (!trie) {
        RETURN_FALSE;
    }

    AlphaChar alpha_key[KEYWORD_MAX_LEN + 1];
    for (size_t i = 0; i < keyword_len; i++) {
        alpha_key[i] = (AlphaChar)(unsigned char)keyword[i];
    }
    alpha_key[keyword_len] = TRIE_CHAR_TERM;

    if (!trie_store(trie, alpha_key, -1)) {
        RETURN_FALSE;
    }
    RETURN_TRUE;
}
/* }}} */

/* {{{ proto bool trie_filter_delete(resource trie_tree, string keyword)
 */
PHP_FUNCTION(trie_filter_delete)
{
    zval *trie_resource;
    char *keyword;
    size_t keyword_len;

    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_RESOURCE(trie_resource)
        Z_PARAM_STRING(keyword, keyword_len)
    ZEND_PARSE_PARAMETERS_END();

    if (keyword_len < 1 || keyword_len > KEYWORD_MAX_LEN) {
        php_error_docref(NULL, E_WARNING,
            "keyword length must be in [1, %d] bytes", KEYWORD_MAX_LEN);
        RETURN_FALSE;
    }

    Trie *trie = zend_fetch_resource(Z_RES_P(trie_resource),
        PHP_TRIE_FILTER_RES_NAME, le_trie_filter);
    if (!trie) {
        RETURN_FALSE;
    }

    AlphaChar alpha_key[KEYWORD_MAX_LEN + 1];
    for (size_t i = 0; i < keyword_len; i++) {
        alpha_key[i] = (AlphaChar)(unsigned char)keyword[i];
    }
    alpha_key[keyword_len] = TRIE_CHAR_TERM;

    if (!trie_delete(trie, alpha_key)) {
        RETURN_FALSE;
    }
    RETURN_TRUE;
}
/* }}} */

/* {{{ proto bool trie_filter_save(resource trie_tree, string dict_path)
 */
PHP_FUNCTION(trie_filter_save)
{
    zval *trie_resource;
    char *filename;
    size_t filename_len;

    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_RESOURCE(trie_resource)
        Z_PARAM_STRING(filename, filename_len)
    ZEND_PARSE_PARAMETERS_END();

    if (filename_len < 1) {
        php_error_docref(NULL, E_WARNING, "save path required");
        RETURN_FALSE;
    }

    Trie *trie = zend_fetch_resource(Z_RES_P(trie_resource),
        PHP_TRIE_FILTER_RES_NAME, le_trie_filter);
    if (!trie) {
        RETURN_FALSE;
    }

    /* trie_save returns 0 on success, -1 on failure */
    if (trie_save(trie, filename) != 0) {
        RETURN_FALSE;
    }
    RETURN_TRUE;
}
/* }}} */

/* Internal: search first match */
static int trie_search_one(Trie *trie, const AlphaChar *text, int *offset, TrieData *length)
{
    TrieState *s;
    const AlphaChar *p;
    const AlphaChar *base;

    base = text;
    s = trie_root(trie);
    if (!s) {
        return -1;
    }

    while (*text) {
        p = text;
        if (!trie_state_is_walkable(s, *p)) {
            trie_state_rewind(s);
            text++;
            continue;
        } else {
            trie_state_walk(s, *p++);
        }

        while (trie_state_is_walkable(s, *p) && !trie_state_is_terminal(s)) {
            trie_state_walk(s, *p++);
        }

        if (trie_state_is_terminal(s)) {
            *offset = text - base;
            *length = p - text;
            trie_state_free(s);
            return 1;
        }

        trie_state_rewind(s);
        text++;
    }
    trie_state_free(s);

    return 0;
}

/* Internal: search all matches */
static int trie_search_all(Trie *trie, const AlphaChar *text, zval *data)
{
    TrieState *s;
    const AlphaChar *p;
    const AlphaChar *base;
    zval word;

    base = text;
    s = trie_root(trie);
    if (!s) {
        return -1;
    }

    while (*text) {
        p = text;
        if (!trie_state_is_walkable(s, *p)) {
            trie_state_rewind(s);
            text++;
            continue;
        }

        while (*p && trie_state_is_walkable(s, *p) && !trie_state_is_leaf(s)) {
            trie_state_walk(s, *p++);
            if (trie_state_is_terminal(s)) {
                array_init_size(&word, 2);
                add_next_index_long(&word, text - base);
                add_next_index_long(&word, p - text);
                add_next_index_zval(data, &word);
            }
        }
        trie_state_rewind(s);
        text++;
    }
    trie_state_free(s);

    return 0;
}

/* {{{ proto array trie_filter_search(resource trie_tree, string content)
 */
PHP_FUNCTION(trie_filter_search)
{
    zval *trie_resource;
    char *text;
    size_t text_len;

    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_RESOURCE(trie_resource)
        Z_PARAM_STRING(text, text_len)
    ZEND_PARSE_PARAMETERS_END();

    array_init(return_value);

    if (text_len < 1) {
        return;
    }

    Trie *trie = zend_fetch_resource(Z_RES_P(trie_resource),
        PHP_TRIE_FILTER_RES_NAME, le_trie_filter);
    if (!trie) {
        RETURN_FALSE;
    }

    AlphaChar *alpha_text = emalloc(sizeof(AlphaChar) * (text_len + 1));
    for (size_t i = 0; i < text_len; i++) {
        alpha_text[i] = (AlphaChar)(unsigned char)text[i];
    }
    alpha_text[text_len] = TRIE_CHAR_TERM;

    int offset = -1;
    TrieData length = 0;
    int ret = trie_search_one(trie, alpha_text, &offset, &length);
    efree(alpha_text);

    if (ret == 1) {
        add_next_index_long(return_value, offset);
        add_next_index_long(return_value, length);
    }
}
/* }}} */

/* {{{ proto array trie_filter_search_all(resource trie_tree, string content)
 */
PHP_FUNCTION(trie_filter_search_all)
{
    zval *trie_resource;
    char *text;
    size_t text_len;

    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_RESOURCE(trie_resource)
        Z_PARAM_STRING(text, text_len)
    ZEND_PARSE_PARAMETERS_END();

    array_init(return_value);

    if (text_len < 1) {
        return;
    }

    Trie *trie = zend_fetch_resource(Z_RES_P(trie_resource),
        PHP_TRIE_FILTER_RES_NAME, le_trie_filter);
    if (!trie) {
        RETURN_FALSE;
    }

    AlphaChar *alpha_text = emalloc(sizeof(AlphaChar) * (text_len + 1));
    for (size_t i = 0; i < text_len; i++) {
        alpha_text[i] = (AlphaChar)(unsigned char)text[i];
    }
    alpha_text[text_len] = TRIE_CHAR_TERM;

    trie_search_all(trie, alpha_text, return_value);
    efree(alpha_text);
}
/* }}} */

/* {{{ proto resource trie_filter_read(string dict_bin)
 */
PHP_FUNCTION(trie_filter_read)
{
    char *data;
    size_t data_len;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STRING(data, data_len)
    ZEND_PARSE_PARAMETERS_END();

    FILE *fp = fmemopen(data, data_len, "rb");
    if (!fp) {
        php_error_docref(NULL, E_WARNING, "Unable to open memory stream");
        RETURN_NULL();
    }

    Trie *trie = trie_fread(fp);
    fclose(fp);

    if (!trie) {
        php_error_docref(NULL, E_WARNING, "Unable to read trie from binary data");
        RETURN_NULL();
    }

    RETURN_RES(zend_register_resource(trie, le_trie_filter));
}
/* }}} */

/* {{{ proto string trie_filter_write(resource trie_tree)
 */
PHP_FUNCTION(trie_filter_write)
{
    zval *trie_resource;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_RESOURCE(trie_resource)
    ZEND_PARSE_PARAMETERS_END();

    Trie *trie = zend_fetch_resource(Z_RES_P(trie_resource),
        PHP_TRIE_FILTER_RES_NAME, le_trie_filter);
    if (!trie) {
        RETURN_FALSE;
    }

    char *p = NULL;
    size_t plen = 0;
    FILE *fp = open_memstream(&p, &plen);
    if (!fp) {
        RETURN_FALSE;
    }

    /* trie_fwrite returns 0 on success, -1 on failure */
    int res = trie_fwrite(trie, fp);
    fclose(fp);

    if (res != 0 || !p) {
        if (p) {
            free(p);
        }
        RETURN_FALSE;
    }

    RETVAL_STRINGL(p, plen);
    free(p);
}
/* }}} */

/* {{{ proto bool trie_filter_free(resource trie_tree)
 */
PHP_FUNCTION(trie_filter_free)
{
    zval *trie_resource;

    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_RESOURCE(trie_resource)
    ZEND_PARSE_PARAMETERS_END();

    Trie *trie = zend_fetch_resource(Z_RES_P(trie_resource),
        PHP_TRIE_FILTER_RES_NAME, le_trie_filter);
    if (!trie) {
        RETURN_FALSE;
    }

    /* Check if resource is already freed */
    zend_resource *res = Z_RES_P(trie_resource);
    if (res->ptr == NULL) {
        php_error_docref(NULL, E_WARNING, "Resource already freed");
        RETURN_FALSE;
    }

    zend_list_close(res);
    RETURN_TRUE;
}
/* }}} */
