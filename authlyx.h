// AuthlyX C SDK Version 3.1
#ifndef AUTHLYX_H
#define AUTHLYX_H

#include <stddef.h>

#define AUTHLYX_VERSION "3.1.0"
#define AUTHLYX_VERSION_MAJOR 3
#define AUTHLYX_VERSION_MINOR 1
#define AUTHLYX_VERSION_PATCH 0

#ifdef __cplusplus
extern "C" {
#endif

typedef struct authlyx_client authlyx_client;
typedef struct authlyx_value authlyx_value;
typedef struct authlyx_store authlyx_store;

typedef enum authlyx_type {
    AUTHLYX_NULL = 0,
    AUTHLYX_BOOL = 1,
    AUTHLYX_NUMBER = 2,
    AUTHLYX_STRING = 3,
    AUTHLYX_ARRAY = 4,
    AUTHLYX_OBJECT = 5
} authlyx_type;

typedef enum authlyx_heartbeat {
    AUTHLYX_HEARTBEAT_SERVER = 0,
    AUTHLYX_HEARTBEAT_MANUAL = 1
} authlyx_heartbeat;

typedef struct authlyx_result {
    int success;
    const char *code;
    const char *message;
    const char *kind;
    int status;
    const char *request_id;
    const authlyx_value *data;
    void *storage;
} authlyx_result;

typedef struct authlyx_key {
    const char *key_id;
    const char *public_key_pem;
} authlyx_key;

struct authlyx_store {
    void *context;
    int (*load)(void *context, const char *name, char **value, size_t *length);
    int (*save)(void *context, const char *name, const char *value, size_t length);
    int (*remove)(void *context, const char *name);
    void (*destroy)(void *context);
};

typedef void (*authlyx_connection_callback)(void *context, const char *state);
typedef void (*authlyx_invalidated_callback)(void *context, const authlyx_result *reason);

typedef struct authlyx_options {
    size_t size;
    const char *endpoint;
    const char *system_id;
    authlyx_store *store;
    const char *build_hash;
    double request_timeout;
    int retry_limit;
    authlyx_heartbeat heartbeat;
    int allow_local_http;
    int update_prompt;
    const char *ca_bundle;
    const authlyx_key *response_keys;
    size_t response_key_count;
    const authlyx_key *offline_keys;
    size_t offline_key_count;
    const authlyx_key *script_keys;
    size_t script_key_count;
    authlyx_connection_callback on_connection;
    authlyx_invalidated_callback on_session_invalidated;
    void *callback_context;
} authlyx_options;

void authlyx_options_init(authlyx_options *options);

authlyx_client *authlyx_create(const char *app_key, const char *version, const authlyx_options *options,
                               authlyx_result *error);
void authlyx_destroy(authlyx_client *client);

int authlyx_init(authlyx_client *client, authlyx_result *result);
int authlyx_login(authlyx_client *client, const char *username, const char *password, authlyx_result *result);
int authlyx_license_login(authlyx_client *client, const char *license_key, authlyx_result *result);
int authlyx_device_login(authlyx_client *client, authlyx_result *result);
int authlyx_register(authlyx_client *client, const char *username, const char *password, const char *license_key,
                     authlyx_result *result);
int authlyx_change_password(authlyx_client *client, const char *current_password, const char *new_password,
                            authlyx_result *result);
int authlyx_redeem_license(authlyx_client *client, const char *license_key, authlyx_result *result);
int authlyx_log(authlyx_client *client, const char *message, authlyx_result *result);
int authlyx_get_variable(authlyx_client *client, const char *name, authlyx_result *result);
int authlyx_update_variable(authlyx_client *client, const char *name, const char *value, authlyx_result *result);
int authlyx_get_features(authlyx_client *client, authlyx_result *result);
int authlyx_get_feature(authlyx_client *client, const char *name, authlyx_result *result);
int authlyx_check_feature(authlyx_client *client, const char *name, authlyx_result *result);
int authlyx_get_all_metadata(authlyx_client *client, authlyx_result *result);
int authlyx_get_metadata(authlyx_client *client, const char *key, authlyx_result *result);
int authlyx_check_metadata(authlyx_client *client, const char *key, authlyx_result *result);
int authlyx_set_metadata(authlyx_client *client, const char *key, const char *value, authlyx_result *result);
int authlyx_set_metadata_json(authlyx_client *client, const char *key, const char *value_json,
                              authlyx_result *result);
int authlyx_send_webhook(authlyx_client *client, const char *event, const char *data_json, authlyx_result *result);
int authlyx_get_script(authlyx_client *client, const char *name, long revision, authlyx_result *result);
int authlyx_check_session(authlyx_client *client, authlyx_result *result);
int authlyx_save_offline_access(authlyx_client *client, authlyx_result *result);
int authlyx_logout(authlyx_client *client, authlyx_result *result);

int authlyx_has_access(authlyx_client *client);
int authlyx_has_offline_access(authlyx_client *client);
const char *authlyx_connection(authlyx_client *client);
authlyx_value *authlyx_user_data(authlyx_client *client);
char *authlyx_user_string(authlyx_client *client, const char *key);

void authlyx_result_free(authlyx_result *result);

authlyx_value *authlyx_value_parse(const char *json);
authlyx_value *authlyx_value_copy(const authlyx_value *value);
void authlyx_value_free(authlyx_value *value);
authlyx_type authlyx_value_type(const authlyx_value *value);
const authlyx_value *authlyx_value_get(const authlyx_value *object, const char *key);
const authlyx_value *authlyx_value_at(const authlyx_value *array_or_object, size_t index);
const char *authlyx_value_key(const authlyx_value *object, size_t index);
size_t authlyx_value_size(const authlyx_value *array_or_object);
const char *authlyx_value_string(const authlyx_value *value);
double authlyx_value_number(const authlyx_value *value);
int authlyx_value_bool(const authlyx_value *value);
char *authlyx_value_json(const authlyx_value *value);
char *authlyx_value_text(const authlyx_value *value);

authlyx_store *authlyx_memory_store_create(void);
authlyx_store *authlyx_file_store_create(const char *directory);
authlyx_store *authlyx_protected_store_create(const char *directory);
void authlyx_store_destroy(authlyx_store *store);

void authlyx_free(void *memory);

#ifdef __cplusplus
}
#endif

#endif

#if defined(AUTHLYX_IMPLEMENTATION) && !defined(AUTHLYX_IMPLEMENTED)
#define AUTHLYX_IMPLEMENTED

#if defined(_MSC_VER)
#pragma comment(lib, "bcrypt.lib")
#pragma comment(lib, "crypt32.lib")
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "shell32.lib")
#if !defined(AUTHLYX_USE_CURL)
#pragma comment(lib, "winhttp.lib")
#endif
#endif


#if defined(_WIN32) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif
#if !defined(_WIN32) && !defined(_GNU_SOURCE)
#define _GNU_SOURCE
#endif


#include <stddef.h>
#include <stdint.h>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <pthread.h>
#endif

#define AX_RESPONSE_LIMIT 2000000
#define AX_FILE_LIMIT 1048576

typedef struct ax_buffer {
    char *data;
    size_t length;
    size_t capacity;
    int failed;
} ax_buffer;

static void ax_buffer_init(ax_buffer *buffer);
static void ax_buffer_append(ax_buffer *buffer, const void *data, size_t length);
static void ax_buffer_text(ax_buffer *buffer, const char *text);
static void ax_buffer_char(ax_buffer *buffer, char value);
static char *ax_buffer_finish(ax_buffer *buffer, size_t *length);
static void ax_buffer_release(ax_buffer *buffer);

static char *ax_strdup(const char *text);
static char *ax_strndup(const char *text, size_t length);
static char *ax_concat(const char *first, ...);
static int ax_equal(const char *left, const char *right);
static void ax_wipe(void *memory, size_t length);
static void ax_wipe_free(char *text);

typedef struct ax_member {
    char *key;
    size_t key_length;
    authlyx_value *value;
} ax_member;

struct authlyx_value {
    authlyx_type type;
    int boolean;
    double number;
    char *string;
    size_t length;
    ax_member *members;
    size_t count;
    size_t capacity;
};

static authlyx_value *ax_parse(const char *text, size_t length);
static authlyx_value *ax_null(void);
static authlyx_value *ax_bool(int value);
static authlyx_value *ax_number(double value);
static authlyx_value *ax_string(const char *text);
static authlyx_value *ax_string_n(const char *text, size_t length);
static authlyx_value *ax_object(void);
static authlyx_value *ax_array(void);
static int ax_set(authlyx_value *object, const char *key, authlyx_value *value);
static int ax_push(authlyx_value *array, authlyx_value *value);
static void ax_remove(authlyx_value *object, const char *key);
static const authlyx_value *ax_get(const authlyx_value *object, const char *key);
static const char *ax_get_string(const authlyx_value *object, const char *key);
static int ax_get_integer(const authlyx_value *object, const char *key, int64_t *value);
static int ax_is_integer(const authlyx_value *value);
static int ax_json_equal(const authlyx_value *left, const authlyx_value *right);
static void ax_write(ax_buffer *buffer, const authlyx_value *value);
static char *ax_encode(const authlyx_value *value, size_t *length);
static int ax_parse_time(const char *text, int64_t *milliseconds);

static void ax_sha256(const void *data, size_t length, unsigned char digest[32]);
static void ax_sha512_parts(const void *const *parts, const size_t *lengths, size_t count, unsigned char digest[64]);
static void ax_sha256_hex(const void *data, size_t length, char hex[65]);
static void ax_pbkdf2_sha256(const unsigned char *secret, size_t secret_length, const unsigned char *salt,
                      size_t salt_length, unsigned long iterations, unsigned char *output, size_t output_length);
static int ax_random(void *output, size_t length);
static char *ax_base64(const unsigned char *data, size_t length);
static unsigned char *ax_unbase64(const char *text, size_t *length);
static void ax_hex(const unsigned char *data, size_t length, char *output);
static void ax_ed25519_public_key(unsigned char public_key[32], const unsigned char seed[32]);
static void ax_ed25519_sign(unsigned char signature[64], const unsigned char *message, size_t length,
                     const unsigned char seed[32], const unsigned char public_key[32]);
static int ax_ed25519_verify(const unsigned char signature[64], const unsigned char *message, size_t length,
                      const unsigned char public_key[32]);
static int ax_public_key_from_pem(const char *pem, unsigned char public_key[32]);
static char *ax_public_pem(const unsigned char public_key[32]);
static void ax_key_id(const unsigned char public_key[32], char id[65]);
static int ax_verify_base64(const char *signature, const char *message, size_t length, const unsigned char public_key[32]);
static int ax_constant_equal(const char *left, const char *right);

typedef struct ax_mutex {
#if defined(_WIN32)
    CRITICAL_SECTION section;
    CONDITION_VARIABLE condition;
#else
    pthread_mutex_t mutex;
    pthread_cond_t condition;
#endif
} ax_mutex;

typedef struct ax_thread {
#if defined(_WIN32)
    HANDLE handle;
#else
    pthread_t handle;
    int started;
#endif
} ax_thread;

static void ax_mutex_init(ax_mutex *mutex);
static void ax_mutex_destroy(ax_mutex *mutex);
static void ax_lock(ax_mutex *mutex);
static void ax_unlock(ax_mutex *mutex);
static void ax_wait(ax_mutex *mutex, double seconds);
static void ax_signal(ax_mutex *mutex);
static int ax_thread_start(ax_thread *thread, void (*run)(void *), void *argument);
static void ax_thread_join(ax_thread *thread);
static void ax_sleep(double seconds);
static int64_t ax_wall(void);
static double ax_monotonic(void);

static char *ax_system_id(void);
static char *ax_storage_directory(void);
static authlyx_value *ax_device(void);
static void ax_show_update(const char *title, const char *body, const char *url, int wait);

static int ax_make_directory(const char *path);
static int ax_read_file(const char *path, char **data, size_t *length);
static int ax_write_file(const char *path, const char *data, size_t length);
static int ax_remove_file(const char *path);
static int ax_protect(const char *entropy, const char *data, size_t length, int protect, char **output, size_t *output_length);

typedef struct ax_http ax_http;

typedef struct ax_reply {
    long status;
    char *body;
    size_t length;
    int too_large;
    char *retry_after;
} ax_reply;

enum { AX_HTTP_OK = 0, AX_HTTP_FAILED = 1, AX_HTTP_TIMEOUT = 2 };

static ax_http *ax_http_create(const char *ca_bundle);
static void ax_http_destroy(ax_http *http);
static int ax_http_post(ax_http *http, const char *url, const char *const *headers, size_t header_count, const char *body,
                 size_t length, double timeout, ax_reply *reply);
static void ax_reply_release(ax_reply *reply);
static int64_t ax_http_date(const char *text);

#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

static void ax_buffer_init(ax_buffer *buffer)
{
    buffer->data = NULL;
    buffer->length = 0;
    buffer->capacity = 0;
    buffer->failed = 0;
}

static void ax_buffer_append(ax_buffer *buffer, const void *data, size_t length)
{
    if (buffer->failed || length == 0) {
        return;
    }
    if (length > ((size_t)-1) / 2 - buffer->length) {
        buffer->failed = 1;
        return;
    }
    if (buffer->length + length + 1 > buffer->capacity) {
        size_t capacity = buffer->capacity ? buffer->capacity : 64;
        char *grown;
        while (capacity < buffer->length + length + 1) {
            capacity *= 2;
        }
        grown = (char *)realloc(buffer->data, capacity);
        if (!grown) {
            buffer->failed = 1;
            return;
        }
        buffer->data = grown;
        buffer->capacity = capacity;
    }
    memcpy(buffer->data + buffer->length, data, length);
    buffer->length += length;
    buffer->data[buffer->length] = '\0';
}

static void ax_buffer_text(ax_buffer *buffer, const char *text)
{
    if (text) {
        ax_buffer_append(buffer, text, strlen(text));
    }
}

static void ax_buffer_char(ax_buffer *buffer, char value)
{
    ax_buffer_append(buffer, &value, 1);
}

static char *ax_buffer_finish(ax_buffer *buffer, size_t *length)
{
    char *data;
    if (buffer->failed) {
        ax_buffer_release(buffer);
        return NULL;
    }
    if (!buffer->data) {
        buffer->data = (char *)calloc(1, 1);
        if (!buffer->data) {
            return NULL;
        }
    }
    data = buffer->data;
    if (length) {
        *length = buffer->length;
    }
    ax_buffer_init(buffer);
    return data;
}

static void ax_buffer_release(ax_buffer *buffer)
{
    if (buffer->data) {
        ax_wipe(buffer->data, buffer->capacity);
        free(buffer->data);
    }
    ax_buffer_init(buffer);
}

static char *ax_strndup(const char *text, size_t length)
{
    char *copy = (char *)malloc(length + 1);
    if (copy) {
        if (length) {
            memcpy(copy, text, length);
        }
        copy[length] = '\0';
    }
    return copy;
}

static char *ax_strdup(const char *text)
{
    return text ? ax_strndup(text, strlen(text)) : NULL;
}

static char *ax_concat(const char *first, ...)
{
    ax_buffer buffer;
    const char *part;
    va_list parts;
    ax_buffer_init(&buffer);
    va_start(parts, first);
    for (part = first; part; part = va_arg(parts, const char *)) {
        ax_buffer_text(&buffer, part);
    }
    va_end(parts);
    return ax_buffer_finish(&buffer, NULL);
}

static int ax_equal(const char *left, const char *right)
{
    return left && right && strcmp(left, right) == 0;
}

static void ax_wipe(void *memory, size_t length)
{
    volatile unsigned char *bytes = (volatile unsigned char *)memory;
    if (!memory) {
        return;
    }
    while (length--) {
        *bytes++ = 0;
    }
}

static void ax_wipe_free(char *text)
{
    if (text) {
        ax_wipe(text, strlen(text));
        free(text);
    }
}

void authlyx_free(void *memory)
{
    free(memory);
}

#include <locale.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AX_DEPTH_LIMIT 256

typedef struct ax_parser {
    const unsigned char *text;
    size_t length;
    size_t position;
    int depth;
} ax_parser;

static authlyx_value *ax_value_new(authlyx_type type)
{
    authlyx_value *value = (authlyx_value *)calloc(1, sizeof(authlyx_value));
    if (value) {
        value->type = type;
    }
    return value;
}

static authlyx_value *ax_null(void)
{
    return ax_value_new(AUTHLYX_NULL);
}

static authlyx_value *ax_bool(int boolean)
{
    authlyx_value *value = ax_value_new(AUTHLYX_BOOL);
    if (value) {
        value->boolean = boolean ? 1 : 0;
    }
    return value;
}

static authlyx_value *ax_number(double number)
{
    authlyx_value *value = ax_value_new(AUTHLYX_NUMBER);
    if (value) {
        value->number = number;
    }
    return value;
}

static authlyx_value *ax_string_n(const char *text, size_t length)
{
    authlyx_value *value = ax_value_new(AUTHLYX_STRING);
    if (!value) {
        return NULL;
    }
    value->string = ax_strndup(text ? text : "", text ? length : 0);
    value->length = text ? length : 0;
    if (!value->string) {
        free(value);
        return NULL;
    }
    return value;
}

static authlyx_value *ax_string(const char *text)
{
    return ax_string_n(text, text ? strlen(text) : 0);
}

static authlyx_value *ax_object(void)
{
    return ax_value_new(AUTHLYX_OBJECT);
}

static authlyx_value *ax_array(void)
{
    return ax_value_new(AUTHLYX_ARRAY);
}

void authlyx_value_free(authlyx_value *value)
{
    size_t index;
    if (!value) {
        return;
    }
    for (index = 0; index < value->count; ++index) {
        if (value->members[index].key) {
            ax_wipe(value->members[index].key, value->members[index].key_length);
            free(value->members[index].key);
        }
        authlyx_value_free(value->members[index].value);
    }
    free(value->members);
    if (value->string) {
        ax_wipe(value->string, value->length);
        free(value->string);
    }
    free(value);
}

static int ax_append_member(authlyx_value *container, char *key, size_t key_length, authlyx_value *item)
{
    if (container->count == container->capacity) {
        size_t capacity = container->capacity ? container->capacity * 2 : 8;
        ax_member *grown = (ax_member *)realloc(container->members, capacity * sizeof(ax_member));
        if (!grown) {
            return 0;
        }
        container->members = grown;
        container->capacity = capacity;
    }
    container->members[container->count].key = key;
    container->members[container->count].key_length = key_length;
    container->members[container->count].value = item;
    container->count++;
    return 1;
}

static ax_member *ax_find(const authlyx_value *object, const char *key, size_t key_length)
{
    size_t index;
    if (!object || object->type != AUTHLYX_OBJECT) {
        return NULL;
    }
    for (index = object->count; index > 0; --index) {
        ax_member *member = &object->members[index - 1];
        if (member->key_length == key_length && memcmp(member->key, key, key_length) == 0) {
            return member;
        }
    }
    return NULL;
}

static int ax_set(authlyx_value *object, const char *key, authlyx_value *value)
{
    ax_member *existing;
    char *copy;
    size_t length = strlen(key);
    if (!object || !value || object->type != AUTHLYX_OBJECT) {
        authlyx_value_free(value);
        return 0;
    }
    existing = ax_find(object, key, length);
    if (existing) {
        authlyx_value_free(existing->value);
        existing->value = value;
        return 1;
    }
    copy = ax_strndup(key, length);
    if (!copy || !ax_append_member(object, copy, length, value)) {
        free(copy);
        authlyx_value_free(value);
        return 0;
    }
    return 1;
}

static int ax_push(authlyx_value *array, authlyx_value *value)
{
    if (!array || !value || array->type != AUTHLYX_ARRAY || !ax_append_member(array, NULL, 0, value)) {
        authlyx_value_free(value);
        return 0;
    }
    return 1;
}

static void ax_remove(authlyx_value *object, const char *key)
{
    size_t index;
    size_t length = strlen(key);
    if (!object || object->type != AUTHLYX_OBJECT) {
        return;
    }
    for (index = 0; index < object->count; ++index) {
        ax_member *member = &object->members[index];
        if (member->key_length == length && memcmp(member->key, key, length) == 0) {
            free(member->key);
            authlyx_value_free(member->value);
            memmove(member, member + 1, (object->count - index - 1) * sizeof(ax_member));
            object->count--;
            --index;
        }
    }
}

static const authlyx_value *ax_get(const authlyx_value *object, const char *key)
{
    ax_member *member = key ? ax_find(object, key, strlen(key)) : NULL;
    return member ? member->value : NULL;
}

static const char *ax_get_string(const authlyx_value *object, const char *key)
{
    const authlyx_value *value = ax_get(object, key);
    return value && value->type == AUTHLYX_STRING ? value->string : NULL;
}

static int ax_is_integer(const authlyx_value *value)
{
    return value && value->type == AUTHLYX_NUMBER && value->number == floor(value->number) &&
           fabs(value->number) <= 9007199254740991.0;
}

static int ax_get_integer(const authlyx_value *object, const char *key, int64_t *result)
{
    const authlyx_value *value = ax_get(object, key);
    if (!ax_is_integer(value)) {
        return 0;
    }
    *result = (int64_t)value->number;
    return 1;
}

static void ax_skip(ax_parser *parser)
{
    while (parser->position < parser->length) {
        unsigned char c = parser->text[parser->position];
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r') {
            break;
        }
        parser->position++;
    }
}

static int ax_hex_digit(unsigned char c)
{
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    return -1;
}

static int ax_read_unit(ax_parser *parser, unsigned long *unit)
{
    size_t index;
    *unit = 0;
    if (parser->position + 4 > parser->length) {
        return 0;
    }
    for (index = 0; index < 4; ++index) {
        int digit = ax_hex_digit(parser->text[parser->position + index]);
        if (digit < 0) {
            return 0;
        }
        *unit = (*unit << 4) | (unsigned long)digit;
    }
    parser->position += 4;
    return 1;
}

static void ax_put_code_point(ax_buffer *buffer, unsigned long code)
{
    char bytes[4];
    if (code < 0x80) {
        bytes[0] = (char)code;
        ax_buffer_append(buffer, bytes, 1);
    } else if (code < 0x800) {
        bytes[0] = (char)(0xC0 | (code >> 6));
        bytes[1] = (char)(0x80 | (code & 0x3F));
        ax_buffer_append(buffer, bytes, 2);
    } else if (code < 0x10000) {
        bytes[0] = (char)(0xE0 | (code >> 12));
        bytes[1] = (char)(0x80 | ((code >> 6) & 0x3F));
        bytes[2] = (char)(0x80 | (code & 0x3F));
        ax_buffer_append(buffer, bytes, 3);
    } else {
        bytes[0] = (char)(0xF0 | (code >> 18));
        bytes[1] = (char)(0x80 | ((code >> 12) & 0x3F));
        bytes[2] = (char)(0x80 | ((code >> 6) & 0x3F));
        bytes[3] = (char)(0x80 | (code & 0x3F));
        ax_buffer_append(buffer, bytes, 4);
    }
}

static size_t ax_utf8_sequence(const unsigned char *text, size_t available)
{
    unsigned char c = text[0];
    if (c < 0x80) {
        return 1;
    }
    if (c >= 0xC2 && c <= 0xDF) {
        return available >= 2 && (text[1] & 0xC0) == 0x80 ? 2 : 0;
    }
    if (c >= 0xE0 && c <= 0xEF) {
        if (available < 3 || (text[1] & 0xC0) != 0x80 || (text[2] & 0xC0) != 0x80) {
            return 0;
        }
        if ((c == 0xE0 && text[1] < 0xA0) || (c == 0xED && text[1] >= 0xA0)) {
            return 0;
        }
        return 3;
    }
    if (c >= 0xF0 && c <= 0xF4) {
        if (available < 4 || (text[1] & 0xC0) != 0x80 || (text[2] & 0xC0) != 0x80 || (text[3] & 0xC0) != 0x80) {
            return 0;
        }
        if ((c == 0xF0 && text[1] < 0x90) || (c == 0xF4 && text[1] >= 0x90)) {
            return 0;
        }
        return 4;
    }
    return 0;
}

static int ax_parse_string(ax_parser *parser, char **output, size_t *output_length)
{
    ax_buffer buffer;
    ax_buffer_init(&buffer);
    parser->position++;
    while (parser->position < parser->length) {
        unsigned char c = parser->text[parser->position];
        if (c == '"') {
            parser->position++;
            *output = ax_buffer_finish(&buffer, output_length);
            return *output != NULL;
        }
        if (c < 0x20) {
            break;
        }
        if (c == '\\') {
            unsigned char escape;
            parser->position++;
            if (parser->position >= parser->length) {
                break;
            }
            escape = parser->text[parser->position++];
            if (escape == '"' || escape == '\\' || escape == '/') {
                ax_buffer_char(&buffer, (char)escape);
            } else if (escape == 'b') {
                ax_buffer_char(&buffer, '\b');
            } else if (escape == 'f') {
                ax_buffer_char(&buffer, '\f');
            } else if (escape == 'n') {
                ax_buffer_char(&buffer, '\n');
            } else if (escape == 'r') {
                ax_buffer_char(&buffer, '\r');
            } else if (escape == 't') {
                ax_buffer_char(&buffer, '\t');
            } else if (escape == 'u') {
                unsigned long unit;
                if (!ax_read_unit(parser, &unit)) {
                    break;
                }
                if (unit >= 0xD800 && unit <= 0xDBFF && parser->position + 6 <= parser->length &&
                    parser->text[parser->position] == '\\' && parser->text[parser->position + 1] == 'u') {
                    size_t saved = parser->position;
                    unsigned long low;
                    parser->position += 2;
                    if (ax_read_unit(parser, &low) && low >= 0xDC00 && low <= 0xDFFF) {
                        unit = 0x10000 + ((unit - 0xD800) << 10) + (low - 0xDC00);
                    } else {
                        parser->position = saved;
                    }
                }
                ax_put_code_point(&buffer, unit);
            } else {
                break;
            }
        } else {
            size_t size = ax_utf8_sequence(parser->text + parser->position, parser->length - parser->position);
            if (!size) {
                break;
            }
            ax_buffer_append(&buffer, parser->text + parser->position, size);
            parser->position += size;
        }
    }
    ax_buffer_release(&buffer);
    return 0;
}

static double ax_strtod(const char *text, size_t length, int *valid)
{
    char local[128];
    char *end;
    double result;
    const struct lconv *conventions = localeconv();
    char point = conventions && conventions->decimal_point && conventions->decimal_point[0]
                     ? conventions->decimal_point[0]
                     : '.';
    size_t index;
    *valid = 0;
    if (length >= sizeof local) {
        return 0;
    }
    for (index = 0; index < length; ++index) {
        local[index] = text[index] == '.' ? point : text[index];
    }
    local[length] = '\0';
    result = strtod(local, &end);
    *valid = end == local + length && fabs(result) <= 1.7976931348623157e308;
    return result;
}

static authlyx_value *ax_parse_value(ax_parser *parser);

static authlyx_value *ax_parse_number(ax_parser *parser)
{
    size_t start = parser->position;
    const unsigned char *text = parser->text;
    int valid;
    double number;
    if (parser->position < parser->length && text[parser->position] == '-') {
        parser->position++;
    }
    if (parser->position >= parser->length) {
        return NULL;
    }
    if (text[parser->position] == '0') {
        parser->position++;
    } else if (text[parser->position] >= '1' && text[parser->position] <= '9') {
        while (parser->position < parser->length && text[parser->position] >= '0' && text[parser->position] <= '9') {
            parser->position++;
        }
    } else {
        return NULL;
    }
    if (parser->position < parser->length && text[parser->position] == '.') {
        parser->position++;
        if (parser->position >= parser->length || text[parser->position] < '0' || text[parser->position] > '9') {
            return NULL;
        }
        while (parser->position < parser->length && text[parser->position] >= '0' && text[parser->position] <= '9') {
            parser->position++;
        }
    }
    if (parser->position < parser->length && (text[parser->position] == 'e' || text[parser->position] == 'E')) {
        parser->position++;
        if (parser->position < parser->length && (text[parser->position] == '+' || text[parser->position] == '-')) {
            parser->position++;
        }
        if (parser->position >= parser->length || text[parser->position] < '0' || text[parser->position] > '9') {
            return NULL;
        }
        while (parser->position < parser->length && text[parser->position] >= '0' && text[parser->position] <= '9') {
            parser->position++;
        }
    }
    number = ax_strtod((const char *)text + start, parser->position - start, &valid);
    return valid ? ax_number(number) : NULL;
}

static int ax_literal(ax_parser *parser, const char *word)
{
    size_t length = strlen(word);
    if (parser->position + length > parser->length || memcmp(parser->text + parser->position, word, length) != 0) {
        return 0;
    }
    parser->position += length;
    return 1;
}

static authlyx_value *ax_parse_container(ax_parser *parser, int object)
{
    authlyx_value *container = object ? ax_object() : ax_array();
    char close = object ? '}' : ']';
    if (!container || ++parser->depth > AX_DEPTH_LIMIT) {
        authlyx_value_free(container);
        return NULL;
    }
    parser->position++;
    ax_skip(parser);
    if (parser->position < parser->length && parser->text[parser->position] == (unsigned char)close) {
        parser->position++;
        parser->depth--;
        return container;
    }
    for (;;) {
        char *key = NULL;
        size_t key_length = 0;
        authlyx_value *item;
        ax_skip(parser);
        if (object) {
            if (parser->position >= parser->length || parser->text[parser->position] != '"' ||
                !ax_parse_string(parser, &key, &key_length)) {
                break;
            }
            ax_skip(parser);
            if (parser->position >= parser->length || parser->text[parser->position] != ':') {
                free(key);
                break;
            }
            parser->position++;
            ax_skip(parser);
        }
        item = ax_parse_value(parser);
        if (!item) {
            free(key);
            break;
        }
        if (object) {
            ax_member *existing = ax_find(container, key, key_length);
            if (existing) {
                authlyx_value_free(existing->value);
                existing->value = item;
                free(key);
            } else if (!ax_append_member(container, key, key_length, item)) {
                free(key);
                authlyx_value_free(item);
                break;
            }
        } else if (!ax_append_member(container, NULL, 0, item)) {
            authlyx_value_free(item);
            break;
        }
        ax_skip(parser);
        if (parser->position >= parser->length) {
            break;
        }
        if (parser->text[parser->position] == ',') {
            parser->position++;
            continue;
        }
        if (parser->text[parser->position] == (unsigned char)close) {
            parser->position++;
            parser->depth--;
            return container;
        }
        break;
    }
    authlyx_value_free(container);
    return NULL;
}

static authlyx_value *ax_parse_value(ax_parser *parser)
{
    unsigned char c;
    ax_skip(parser);
    if (parser->position >= parser->length) {
        return NULL;
    }
    c = parser->text[parser->position];
    if (c == '{' || c == '[') {
        return ax_parse_container(parser, c == '{');
    }
    if (c == '"') {
        char *text;
        size_t length;
        authlyx_value *value;
        if (!ax_parse_string(parser, &text, &length)) {
            return NULL;
        }
        value = ax_value_new(AUTHLYX_STRING);
        if (!value) {
            free(text);
            return NULL;
        }
        value->string = text;
        value->length = length;
        return value;
    }
    if (c == 't') {
        return ax_literal(parser, "true") ? ax_bool(1) : NULL;
    }
    if (c == 'f') {
        return ax_literal(parser, "false") ? ax_bool(0) : NULL;
    }
    if (c == 'n') {
        return ax_literal(parser, "null") ? ax_null() : NULL;
    }
    return ax_parse_number(parser);
}

static authlyx_value *ax_parse(const char *text, size_t length)
{
    ax_parser parser;
    authlyx_value *value;
    if (!text) {
        return NULL;
    }
    parser.text = (const unsigned char *)text;
    parser.length = length;
    parser.position = 0;
    parser.depth = 0;
    if (length >= 3 && memcmp(text, "\xEF\xBB\xBF", 3) == 0) {
        parser.position = 3;
    }
    value = ax_parse_value(&parser);
    ax_skip(&parser);
    if (value && parser.position != parser.length) {
        authlyx_value_free(value);
        return NULL;
    }
    return value;
}

static void ax_write_string(ax_buffer *buffer, const char *text, size_t length)
{
    static const char digits[] = "0123456789abcdef";
    const unsigned char *bytes = (const unsigned char *)text;
    size_t position = 0;
    ax_buffer_char(buffer, '"');
    while (position < length) {
        unsigned char c = bytes[position];
        size_t size;
        if (c == '"' || c == '\\') {
            char escaped[2];
            escaped[0] = '\\';
            escaped[1] = (char)c;
            ax_buffer_append(buffer, escaped, 2);
            position++;
            continue;
        }
        if (c < 0x20) {
            char escaped[6];
            const char *simple = c == '\b' ? "\\b" : c == '\f' ? "\\f" : c == '\n' ? "\\n" : c == '\r' ? "\\r" : c == '\t' ? "\\t" : NULL;
            if (simple) {
                ax_buffer_text(buffer, simple);
            } else {
                escaped[0] = '\\';
                escaped[1] = 'u';
                escaped[2] = '0';
                escaped[3] = '0';
                escaped[4] = digits[c >> 4];
                escaped[5] = digits[c & 15];
                ax_buffer_append(buffer, escaped, 6);
            }
            position++;
            continue;
        }
        if (c == 0xED && position + 2 < length && bytes[position + 1] >= 0xA0 && (bytes[position + 1] & 0xC0) == 0x80 &&
            (bytes[position + 2] & 0xC0) == 0x80) {
            unsigned long unit = ((unsigned long)(c & 0x0F) << 12) | ((unsigned long)(bytes[position + 1] & 0x3F) << 6) |
                                 (unsigned long)(bytes[position + 2] & 0x3F);
            char escaped[6];
            escaped[0] = '\\';
            escaped[1] = 'u';
            escaped[2] = digits[(unit >> 12) & 15];
            escaped[3] = digits[(unit >> 8) & 15];
            escaped[4] = digits[(unit >> 4) & 15];
            escaped[5] = digits[unit & 15];
            ax_buffer_append(buffer, escaped, 6);
            position += 3;
            continue;
        }
        size = ax_utf8_sequence(bytes + position, length - position);
        if (!size) {
            buffer->failed = 1;
            return;
        }
        ax_buffer_append(buffer, bytes + position, size);
        position += size;
    }
    ax_buffer_char(buffer, '"');
}

static void ax_write_number(ax_buffer *buffer, double number)
{
    char text[64];
    const struct lconv *conventions = localeconv();
    char point = conventions && conventions->decimal_point && conventions->decimal_point[0]
                     ? conventions->decimal_point[0]
                     : '.';
    int precision;
    char *exponent;
    size_t index;
    if (number != number || number - number != 0) {
        buffer->failed = 1;
        return;
    }
    if (number == floor(number) && fabs(number) < 1e21) {
        snprintf(text, sizeof text, "%.0f", number);
        ax_buffer_text(buffer, strcmp(text, "-0") == 0 ? "0" : text);
        return;
    }
    for (precision = 15; precision <= 17; ++precision) {
        int valid;
        snprintf(text, sizeof text, "%.*g", precision, number);
        for (index = 0; text[index]; ++index) {
            if (text[index] == point) {
                text[index] = '.';
            }
        }
        if (ax_strtod(text, strlen(text), &valid) == number && valid) {
            break;
        }
    }
    exponent = strchr(text, 'e');
    if (exponent) {
        char *digits = exponent + 1;
        char sign = '+';
        if (*digits == '+' || *digits == '-') {
            sign = *digits++;
        }
        while (*digits == '0' && digits[1]) {
            digits++;
        }
        ax_buffer_append(buffer, text, (size_t)(exponent - text));
        ax_buffer_char(buffer, 'e');
        ax_buffer_char(buffer, sign);
        ax_buffer_text(buffer, digits);
        return;
    }
    ax_buffer_text(buffer, text);
}

static void ax_write(ax_buffer *buffer, const authlyx_value *value)
{
    size_t index;
    if (!value) {
        buffer->failed = 1;
        return;
    }
    switch (value->type) {
    case AUTHLYX_NULL:
        ax_buffer_text(buffer, "null");
        break;
    case AUTHLYX_BOOL:
        ax_buffer_text(buffer, value->boolean ? "true" : "false");
        break;
    case AUTHLYX_NUMBER:
        ax_write_number(buffer, value->number);
        break;
    case AUTHLYX_STRING:
        ax_write_string(buffer, value->string, value->length);
        break;
    case AUTHLYX_ARRAY:
        ax_buffer_char(buffer, '[');
        for (index = 0; index < value->count; ++index) {
            if (index) {
                ax_buffer_char(buffer, ',');
            }
            ax_write(buffer, value->members[index].value);
        }
        ax_buffer_char(buffer, ']');
        break;
    case AUTHLYX_OBJECT:
        ax_buffer_char(buffer, '{');
        for (index = 0; index < value->count; ++index) {
            if (index) {
                ax_buffer_char(buffer, ',');
            }
            ax_write_string(buffer, value->members[index].key, value->members[index].key_length);
            ax_buffer_char(buffer, ':');
            ax_write(buffer, value->members[index].value);
        }
        ax_buffer_char(buffer, '}');
        break;
    }
}

static char *ax_encode(const authlyx_value *value, size_t *length)
{
    ax_buffer buffer;
    ax_buffer_init(&buffer);
    ax_write(&buffer, value);
    return ax_buffer_finish(&buffer, length);
}

static int ax_json_equal(const authlyx_value *left, const authlyx_value *right)
{
    size_t index;
    if (!left || !right || left->type != right->type) {
        return 0;
    }
    switch (left->type) {
    case AUTHLYX_NULL:
        return 1;
    case AUTHLYX_BOOL:
        return left->boolean == right->boolean;
    case AUTHLYX_NUMBER:
        return left->number == right->number;
    case AUTHLYX_STRING:
        return left->length == right->length && memcmp(left->string, right->string, left->length) == 0;
    case AUTHLYX_ARRAY:
        if (left->count != right->count) {
            return 0;
        }
        for (index = 0; index < left->count; ++index) {
            if (!ax_json_equal(left->members[index].value, right->members[index].value)) {
                return 0;
            }
        }
        return 1;
    case AUTHLYX_OBJECT:
        if (left->count != right->count) {
            return 0;
        }
        for (index = 0; index < left->count; ++index) {
            const ax_member *member = &left->members[index];
            const ax_member *other = ax_find(right, member->key, member->key_length);
            if (!other || !ax_json_equal(member->value, other->value)) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

static int64_t ax_days_from_civil(int64_t year, unsigned month, unsigned day)
{
    int64_t era;
    unsigned year_of_era;
    unsigned day_of_year;
    unsigned day_of_era;
    year -= month <= 2;
    era = (year >= 0 ? year : year - 399) / 400;
    year_of_era = (unsigned)(year - era * 400);
    day_of_year = (153 * (month + (month > 2 ? -3 : 9)) + 2) / 5 + day - 1;
    day_of_era = year_of_era * 365 + year_of_era / 4 - year_of_era / 100 + day_of_year;
    return era * 146097 + (int64_t)day_of_era - 719468;
}

static int ax_digits(const char *text, size_t count, unsigned *value)
{
    size_t index;
    *value = 0;
    for (index = 0; index < count; ++index) {
        if (text[index] < '0' || text[index] > '9') {
            return 0;
        }
        *value = *value * 10 + (unsigned)(text[index] - '0');
    }
    return 1;
}

static int ax_parse_time(const char *text, int64_t *milliseconds)
{
    unsigned year, month, day, hour, minute, second, fraction = 0;
    size_t length;
    const char *cursor;
    if (!text) {
        return 0;
    }
    length = strlen(text);
    if (length < 20 || text[4] != '-' || text[7] != '-' || text[10] != 'T' || text[13] != ':' || text[16] != ':' ||
        !ax_digits(text, 4, &year) || !ax_digits(text + 5, 2, &month) || !ax_digits(text + 8, 2, &day) ||
        !ax_digits(text + 11, 2, &hour) || !ax_digits(text + 14, 2, &minute) || !ax_digits(text + 17, 2, &second)) {
        return 0;
    }
    if (month < 1 || month > 12 || day < 1 || day > 31 || hour > 23 || minute > 59 || second > 60) {
        return 0;
    }
    cursor = text + 19;
    if (*cursor == '.') {
        unsigned scale = 100;
        size_t count = 0;
        cursor++;
        while (*cursor >= '0' && *cursor <= '9') {
            if (count < 3) {
                fraction += (unsigned)(*cursor - '0') * scale;
                scale /= 10;
            }
            count++;
            cursor++;
        }
        if (count == 0 || count > 9) {
            return 0;
        }
    }
    if (cursor[0] != 'Z' || cursor[1] != '\0') {
        return 0;
    }
    *milliseconds = ((ax_days_from_civil((int64_t)year, month, day) * 86400 + (int64_t)hour * 3600 +
                      (int64_t)minute * 60 + (int64_t)second) *
                     1000) +
                    (int64_t)fraction;
    return 1;
}

authlyx_value *authlyx_value_parse(const char *json)
{
    return json ? ax_parse(json, strlen(json)) : NULL;
}

authlyx_value *authlyx_value_copy(const authlyx_value *value)
{
    authlyx_value *copy;
    size_t index;
    if (!value) {
        return NULL;
    }
    if (value->type == AUTHLYX_STRING) {
        return ax_string_n(value->string, value->length);
    }
    copy = ax_value_new(value->type);
    if (!copy) {
        return NULL;
    }
    copy->boolean = value->boolean;
    copy->number = value->number;
    for (index = 0; index < value->count; ++index) {
        const ax_member *member = &value->members[index];
        char *key = member->key ? ax_strndup(member->key, member->key_length) : NULL;
        authlyx_value *item = authlyx_value_copy(member->value);
        if (!item || (member->key && !key) || !ax_append_member(copy, key, member->key_length, item)) {
            free(key);
            authlyx_value_free(item);
            authlyx_value_free(copy);
            return NULL;
        }
    }
    return copy;
}

authlyx_type authlyx_value_type(const authlyx_value *value)
{
    return value ? value->type : AUTHLYX_NULL;
}

const authlyx_value *authlyx_value_get(const authlyx_value *object, const char *key)
{
    return ax_get(object, key);
}

const authlyx_value *authlyx_value_at(const authlyx_value *value, size_t index)
{
    if (!value || (value->type != AUTHLYX_ARRAY && value->type != AUTHLYX_OBJECT) || index >= value->count) {
        return NULL;
    }
    return value->members[index].value;
}

const char *authlyx_value_key(const authlyx_value *object, size_t index)
{
    if (!object || object->type != AUTHLYX_OBJECT || index >= object->count) {
        return NULL;
    }
    return object->members[index].key;
}

size_t authlyx_value_size(const authlyx_value *value)
{
    return value && (value->type == AUTHLYX_ARRAY || value->type == AUTHLYX_OBJECT) ? value->count : 0;
}

const char *authlyx_value_string(const authlyx_value *value)
{
    return value && value->type == AUTHLYX_STRING ? value->string : NULL;
}

double authlyx_value_number(const authlyx_value *value)
{
    return value && value->type == AUTHLYX_NUMBER ? value->number : 0;
}

int authlyx_value_bool(const authlyx_value *value)
{
    return value && value->type == AUTHLYX_BOOL && value->boolean;
}

char *authlyx_value_json(const authlyx_value *value)
{
    return value ? ax_encode(value, NULL) : NULL;
}

char *authlyx_value_text(const authlyx_value *value)
{
    if (!value || value->type == AUTHLYX_NULL) {
        return NULL;
    }
    if (value->type == AUTHLYX_STRING) {
        return ax_strndup(value->string, value->length);
    }
    return ax_encode(value, NULL);
}

#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#include <bcrypt.h>
#else
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#ifndef O_CLOEXEC
#define O_CLOEXEC 0
#endif
#if defined(__linux__)
#include <sys/syscall.h>
#endif
#endif

typedef struct ax_sha256_context {
    uint32_t state[8];
    unsigned char block[64];
    size_t used;
    uint64_t total;
} ax_sha256_context;

typedef struct ax_sha512_context {
    uint64_t state[8];
    unsigned char block[128];
    size_t used;
    uint64_t total;
} ax_sha512_context;

static const uint32_t ax_k256[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};

static const uint64_t ax_k512[80] = {
    0x428a2f98d728ae22ULL, 0x7137449123ef65cdULL, 0xb5c0fbcfec4d3b2fULL, 0xe9b5dba58189dbbcULL,
    0x3956c25bf348b538ULL, 0x59f111f1b605d019ULL, 0x923f82a4af194f9bULL, 0xab1c5ed5da6d8118ULL,
    0xd807aa98a3030242ULL, 0x12835b0145706fbeULL, 0x243185be4ee4b28cULL, 0x550c7dc3d5ffb4e2ULL,
    0x72be5d74f27b896fULL, 0x80deb1fe3b1696b1ULL, 0x9bdc06a725c71235ULL, 0xc19bf174cf692694ULL,
    0xe49b69c19ef14ad2ULL, 0xefbe4786384f25e3ULL, 0x0fc19dc68b8cd5b5ULL, 0x240ca1cc77ac9c65ULL,
    0x2de92c6f592b0275ULL, 0x4a7484aa6ea6e483ULL, 0x5cb0a9dcbd41fbd4ULL, 0x76f988da831153b5ULL,
    0x983e5152ee66dfabULL, 0xa831c66d2db43210ULL, 0xb00327c898fb213fULL, 0xbf597fc7beef0ee4ULL,
    0xc6e00bf33da88fc2ULL, 0xd5a79147930aa725ULL, 0x06ca6351e003826fULL, 0x142929670a0e6e70ULL,
    0x27b70a8546d22ffcULL, 0x2e1b21385c26c926ULL, 0x4d2c6dfc5ac42aedULL, 0x53380d139d95b3dfULL,
    0x650a73548baf63deULL, 0x766a0abb3c77b2a8ULL, 0x81c2c92e47edaee6ULL, 0x92722c851482353bULL,
    0xa2bfe8a14cf10364ULL, 0xa81a664bbc423001ULL, 0xc24b8b70d0f89791ULL, 0xc76c51a30654be30ULL,
    0xd192e819d6ef5218ULL, 0xd69906245565a910ULL, 0xf40e35855771202aULL, 0x106aa07032bbd1b8ULL,
    0x19a4c116b8d2d0c8ULL, 0x1e376c085141ab53ULL, 0x2748774cdf8eeb99ULL, 0x34b0bcb5e19b48a8ULL,
    0x391c0cb3c5c95a63ULL, 0x4ed8aa4ae3418acbULL, 0x5b9cca4f7763e373ULL, 0x682e6ff3d6b2b8a3ULL,
    0x748f82ee5defb2fcULL, 0x78a5636f43172f60ULL, 0x84c87814a1f0ab72ULL, 0x8cc702081a6439ecULL,
    0x90befffa23631e28ULL, 0xa4506cebde82bde9ULL, 0xbef9a3f7b2c67915ULL, 0xc67178f2e372532bULL,
    0xca273eceea26619cULL, 0xd186b8c721c0c207ULL, 0xeada7dd6cde0eb1eULL, 0xf57d4f7fee6ed178ULL,
    0x06f067aa72176fbaULL, 0x0a637dc5a2c898a6ULL, 0x113f9804bef90daeULL, 0x1b710b35131c471bULL,
    0x28db77f523047d84ULL, 0x32caab7b40c72493ULL, 0x3c9ebe0a15c9bebcULL, 0x431d67c49c100d4cULL,
    0x4cc5d4becb3e42b6ULL, 0x597f299cfc657e2aULL, 0x5fcb6fab3ad6faecULL, 0x6c44198c4a475817ULL};

#define AX_ROTR32(x, n) (((x) >> (n)) | ((x) << (32 - (n))))
#define AX_ROTR64(x, n) (((x) >> (n)) | ((x) << (64 - (n))))

static void ax_sha256_compress(uint32_t state[8], const unsigned char block[64])
{
    uint32_t w[64], a, b, c, d, e, f, g, h;
    int i;
    for (i = 0; i < 16; ++i) {
        w[i] = ((uint32_t)block[i * 4] << 24) | ((uint32_t)block[i * 4 + 1] << 16) |
               ((uint32_t)block[i * 4 + 2] << 8) | (uint32_t)block[i * 4 + 3];
    }
    for (i = 16; i < 64; ++i) {
        uint32_t s0 = AX_ROTR32(w[i - 15], 7) ^ AX_ROTR32(w[i - 15], 18) ^ (w[i - 15] >> 3);
        uint32_t s1 = AX_ROTR32(w[i - 2], 17) ^ AX_ROTR32(w[i - 2], 19) ^ (w[i - 2] >> 10);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    a = state[0];
    b = state[1];
    c = state[2];
    d = state[3];
    e = state[4];
    f = state[5];
    g = state[6];
    h = state[7];
    for (i = 0; i < 64; ++i) {
        uint32_t t1 = h + (AX_ROTR32(e, 6) ^ AX_ROTR32(e, 11) ^ AX_ROTR32(e, 25)) + ((e & f) ^ (~e & g)) + ax_k256[i] + w[i];
        uint32_t t2 = (AX_ROTR32(a, 2) ^ AX_ROTR32(a, 13) ^ AX_ROTR32(a, 22)) + ((a & b) ^ (a & c) ^ (b & c));
        h = g;
        g = f;
        f = e;
        e = d + t1;
        d = c;
        c = b;
        b = a;
        a = t1 + t2;
    }
    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    state[4] += e;
    state[5] += f;
    state[6] += g;
    state[7] += h;
}

static void ax_sha256_init(ax_sha256_context *context)
{
    static const uint32_t initial[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
                                        0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
    memcpy(context->state, initial, sizeof initial);
    context->used = 0;
    context->total = 0;
}

static void ax_sha256_update(ax_sha256_context *context, const void *data, size_t length)
{
    const unsigned char *bytes = (const unsigned char *)data;
    context->total += length;
    while (length) {
        size_t take = 64 - context->used;
        if (take > length) {
            take = length;
        }
        memcpy(context->block + context->used, bytes, take);
        context->used += take;
        bytes += take;
        length -= take;
        if (context->used == 64) {
            ax_sha256_compress(context->state, context->block);
            context->used = 0;
        }
    }
}

static void ax_sha256_final(ax_sha256_context *context, unsigned char digest[32])
{
    uint64_t bits = context->total * 8;
    int i;
    context->block[context->used++] = 0x80;
    if (context->used > 56) {
        memset(context->block + context->used, 0, 64 - context->used);
        ax_sha256_compress(context->state, context->block);
        context->used = 0;
    }
    memset(context->block + context->used, 0, 56 - context->used);
    for (i = 0; i < 8; ++i) {
        context->block[63 - i] = (unsigned char)(bits >> (i * 8));
    }
    ax_sha256_compress(context->state, context->block);
    for (i = 0; i < 8; ++i) {
        digest[i * 4] = (unsigned char)(context->state[i] >> 24);
        digest[i * 4 + 1] = (unsigned char)(context->state[i] >> 16);
        digest[i * 4 + 2] = (unsigned char)(context->state[i] >> 8);
        digest[i * 4 + 3] = (unsigned char)context->state[i];
    }
    ax_wipe(context, sizeof *context);
}

static void ax_sha512_compress(uint64_t state[8], const unsigned char block[128])
{
    uint64_t w[80], a, b, c, d, e, f, g, h;
    int i, j;
    for (i = 0; i < 16; ++i) {
        w[i] = 0;
        for (j = 0; j < 8; ++j) {
            w[i] = (w[i] << 8) | block[i * 8 + j];
        }
    }
    for (i = 16; i < 80; ++i) {
        uint64_t s0 = AX_ROTR64(w[i - 15], 1) ^ AX_ROTR64(w[i - 15], 8) ^ (w[i - 15] >> 7);
        uint64_t s1 = AX_ROTR64(w[i - 2], 19) ^ AX_ROTR64(w[i - 2], 61) ^ (w[i - 2] >> 6);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    a = state[0];
    b = state[1];
    c = state[2];
    d = state[3];
    e = state[4];
    f = state[5];
    g = state[6];
    h = state[7];
    for (i = 0; i < 80; ++i) {
        uint64_t t1 = h + (AX_ROTR64(e, 14) ^ AX_ROTR64(e, 18) ^ AX_ROTR64(e, 41)) + ((e & f) ^ (~e & g)) + ax_k512[i] + w[i];
        uint64_t t2 = (AX_ROTR64(a, 28) ^ AX_ROTR64(a, 34) ^ AX_ROTR64(a, 39)) + ((a & b) ^ (a & c) ^ (b & c));
        h = g;
        g = f;
        f = e;
        e = d + t1;
        d = c;
        c = b;
        b = a;
        a = t1 + t2;
    }
    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    state[4] += e;
    state[5] += f;
    state[6] += g;
    state[7] += h;
}

static void ax_sha512_init(ax_sha512_context *context)
{
    static const uint64_t initial[8] = {0x6a09e667f3bcc908ULL, 0xbb67ae8584caa73bULL, 0x3c6ef372fe94f82bULL,
                                        0xa54ff53a5f1d36f1ULL, 0x510e527fade682d1ULL, 0x9b05688c2b3e6c1fULL,
                                        0x1f83d9abfb41bd6bULL, 0x5be0cd19137e2179ULL};
    memcpy(context->state, initial, sizeof initial);
    context->used = 0;
    context->total = 0;
}

static void ax_sha512_update(ax_sha512_context *context, const void *data, size_t length)
{
    const unsigned char *bytes = (const unsigned char *)data;
    context->total += length;
    while (length) {
        size_t take = 128 - context->used;
        if (take > length) {
            take = length;
        }
        memcpy(context->block + context->used, bytes, take);
        context->used += take;
        bytes += take;
        length -= take;
        if (context->used == 128) {
            ax_sha512_compress(context->state, context->block);
            context->used = 0;
        }
    }
}

static void ax_sha512_final(ax_sha512_context *context, unsigned char digest[64])
{
    uint64_t bits = context->total * 8;
    int i, j;
    context->block[context->used++] = 0x80;
    if (context->used > 112) {
        memset(context->block + context->used, 0, 128 - context->used);
        ax_sha512_compress(context->state, context->block);
        context->used = 0;
    }
    memset(context->block + context->used, 0, 120 - context->used);
    for (i = 0; i < 8; ++i) {
        context->block[127 - i] = (unsigned char)(bits >> (i * 8));
    }
    ax_sha512_compress(context->state, context->block);
    for (i = 0; i < 8; ++i) {
        for (j = 0; j < 8; ++j) {
            digest[i * 8 + j] = (unsigned char)(context->state[i] >> (56 - j * 8));
        }
    }
    ax_wipe(context, sizeof *context);
}

static void ax_sha256(const void *data, size_t length, unsigned char digest[32])
{
    ax_sha256_context context;
    ax_sha256_init(&context);
    ax_sha256_update(&context, data, length);
    ax_sha256_final(&context, digest);
}

static void ax_sha512_parts(const void *const *parts, const size_t *lengths, size_t count, unsigned char digest[64])
{
    ax_sha512_context context;
    size_t index;
    ax_sha512_init(&context);
    for (index = 0; index < count; ++index) {
        ax_sha512_update(&context, parts[index], lengths[index]);
    }
    ax_sha512_final(&context, digest);
}

static void ax_hex(const unsigned char *data, size_t length, char *output)
{
    static const char digits[] = "0123456789abcdef";
    size_t index;
    for (index = 0; index < length; ++index) {
        output[index * 2] = digits[data[index] >> 4];
        output[index * 2 + 1] = digits[data[index] & 15];
    }
    output[length * 2] = '\0';
}

static void ax_sha256_hex(const void *data, size_t length, char hex[65])
{
    unsigned char digest[32];
    ax_sha256(data, length, digest);
    ax_hex(digest, 32, hex);
}

static void ax_pbkdf2_sha256(const unsigned char *secret, size_t secret_length, const unsigned char *salt,
                      size_t salt_length, unsigned long iterations, unsigned char *output, size_t output_length)
{
    unsigned char key[64], pad[64], block[32], value[32];
    ax_sha256_context inner, outer, context;
    uint32_t counter = 1;
    size_t index;
    memset(key, 0, sizeof key);
    if (secret_length > 64) {
        ax_sha256(secret, secret_length, key);
    } else if (secret_length) {
        memcpy(key, secret, secret_length);
    }
    for (index = 0; index < 64; ++index) {
        pad[index] = (unsigned char)(key[index] ^ 0x36);
    }
    ax_sha256_init(&inner);
    ax_sha256_update(&inner, pad, 64);
    for (index = 0; index < 64; ++index) {
        pad[index] = (unsigned char)(key[index] ^ 0x5c);
    }
    ax_sha256_init(&outer);
    ax_sha256_update(&outer, pad, 64);
    while (output_length) {
        unsigned char number[4];
        unsigned long round;
        size_t take = output_length < 32 ? output_length : 32;
        number[0] = (unsigned char)(counter >> 24);
        number[1] = (unsigned char)(counter >> 16);
        number[2] = (unsigned char)(counter >> 8);
        number[3] = (unsigned char)counter;
        context = inner;
        ax_sha256_update(&context, salt, salt_length);
        ax_sha256_update(&context, number, 4);
        ax_sha256_final(&context, value);
        context = outer;
        ax_sha256_update(&context, value, 32);
        ax_sha256_final(&context, value);
        memcpy(block, value, 32);
        for (round = 1; round < iterations; ++round) {
            context = inner;
            ax_sha256_update(&context, value, 32);
            ax_sha256_final(&context, value);
            context = outer;
            ax_sha256_update(&context, value, 32);
            ax_sha256_final(&context, value);
            for (index = 0; index < 32; ++index) {
                block[index] ^= value[index];
            }
        }
        memcpy(output, block, take);
        output += take;
        output_length -= take;
        counter++;
    }
    ax_wipe(key, sizeof key);
    ax_wipe(pad, sizeof pad);
    ax_wipe(block, sizeof block);
    ax_wipe(value, sizeof value);
    ax_wipe(&inner, sizeof inner);
    ax_wipe(&outer, sizeof outer);
}

static int ax_random(void *output, size_t length)
{
#if defined(_WIN32)
    return length == 0 || BCryptGenRandom(NULL, (PUCHAR)output, (ULONG)length, BCRYPT_USE_SYSTEM_PREFERRED_RNG) >= 0;
#else
    unsigned char *bytes = (unsigned char *)output;
    int descriptor;
#if defined(__linux__) && defined(SYS_getrandom)
    while (length) {
        long count = syscall(SYS_getrandom, bytes, length, 0);
        if (count < 0) {
            if (errno == EINTR) {
                continue;
            }
            break;
        }
        bytes += count;
        length -= (size_t)count;
    }
    if (!length) {
        return 1;
    }
#endif
    descriptor = open("/dev/urandom", O_RDONLY | O_CLOEXEC);
    if (descriptor < 0) {
        return 0;
    }
    while (length) {
        ssize_t count = read(descriptor, bytes, length);
        if (count <= 0) {
            if (count < 0 && errno == EINTR) {
                continue;
            }
            close(descriptor);
            return 0;
        }
        bytes += count;
        length -= (size_t)count;
    }
    close(descriptor);
    return 1;
#endif
}

static char *ax_base64(const unsigned char *data, size_t length)
{
    static const char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    char *output = (char *)malloc((length + 2) / 3 * 4 + 1);
    size_t index, position = 0;
    if (!output) {
        return NULL;
    }
    for (index = 0; index + 2 < length; index += 3) {
        uint32_t group = ((uint32_t)data[index] << 16) | ((uint32_t)data[index + 1] << 8) | data[index + 2];
        output[position++] = alphabet[(group >> 18) & 63];
        output[position++] = alphabet[(group >> 12) & 63];
        output[position++] = alphabet[(group >> 6) & 63];
        output[position++] = alphabet[group & 63];
    }
    if (index < length) {
        uint32_t group = (uint32_t)data[index] << 16;
        if (index + 1 < length) {
            group |= (uint32_t)data[index + 1] << 8;
        }
        output[position++] = alphabet[(group >> 18) & 63];
        output[position++] = alphabet[(group >> 12) & 63];
        output[position++] = index + 1 < length ? alphabet[(group >> 6) & 63] : '=';
        output[position++] = '=';
    }
    output[position] = '\0';
    return output;
}

static int ax_base64_value(char c)
{
    if (c >= 'A' && c <= 'Z') {
        return c - 'A';
    }
    if (c >= 'a' && c <= 'z') {
        return c - 'a' + 26;
    }
    if (c >= '0' && c <= '9') {
        return c - '0' + 52;
    }
    if (c == '+') {
        return 62;
    }
    if (c == '/') {
        return 63;
    }
    return -1;
}

static unsigned char *ax_unbase64(const char *text, size_t *length)
{
    size_t size, index, position = 0, padding = 0;
    unsigned char *output;
    if (!text) {
        return NULL;
    }
    size = strlen(text);
    if (size % 4 != 0) {
        return NULL;
    }
    if (size && text[size - 1] == '=') {
        padding++;
        if (text[size - 2] == '=') {
            padding++;
        }
    }
    output = (unsigned char *)malloc(size / 4 * 3 + 1);
    if (!output) {
        return NULL;
    }
    for (index = 0; index < size; index += 4) {
        int values[4];
        int slot;
        int last = index + 4 == size;
        for (slot = 0; slot < 4; ++slot) {
            char c = text[index + slot];
            if (c == '=' && last && slot >= 4 - (int)padding) {
                values[slot] = 0;
            } else {
                values[slot] = ax_base64_value(c);
                if (values[slot] < 0) {
                    free(output);
                    return NULL;
                }
            }
        }
        output[position++] = (unsigned char)((values[0] << 2) | (values[1] >> 4));
        if (!last || padding < 2) {
            output[position++] = (unsigned char)(((values[1] & 15) << 4) | (values[2] >> 2));
        }
        if (!last || padding < 1) {
            output[position++] = (unsigned char)(((values[2] & 3) << 6) | values[3]);
        }
    }
    *length = position;
    return output;
}

typedef int64_t ax_gf[16];

static const ax_gf ax_gf0 = {0};
static const ax_gf ax_gf1 = {1};
static const ax_gf ax_d2 = {0xf159, 0x26b2, 0x9b94, 0xebd6, 0xb156, 0x8283, 0x149a, 0x00e0,
                            0xd130, 0xeef3, 0x80f2, 0x198e, 0xfce7, 0x56df, 0xd9dc, 0x2406};
static const ax_gf ax_d = {0x78a3, 0x1359, 0x4dca, 0x75eb, 0xd8ab, 0x4141, 0x0a4d, 0x0070,
                           0xe898, 0x7779, 0x4079, 0x8cc7, 0xfe73, 0x2b6f, 0x6cee, 0x5203};
static const ax_gf ax_x = {0xd51a, 0x8f25, 0x2d60, 0xc956, 0xa7b2, 0x9525, 0xc760, 0x692c,
                           0xdc5c, 0xfdd6, 0xe231, 0xc0a4, 0x53fe, 0xcd6e, 0x36d3, 0x2169};
static const ax_gf ax_y = {0x6658, 0x6666, 0x6666, 0x6666, 0x6666, 0x6666, 0x6666, 0x6666,
                           0x6666, 0x6666, 0x6666, 0x6666, 0x6666, 0x6666, 0x6666, 0x6666};
static const ax_gf ax_i = {0xa0b0, 0x4a0e, 0x1b27, 0xc4ee, 0xe478, 0xad2f, 0x1806, 0x2f43,
                           0xd7a7, 0x3dfb, 0x0099, 0x2b4d, 0xdf0b, 0x4fc1, 0x2480, 0x2b83};
static const int64_t ax_l[32] = {0xed, 0xd3, 0xf5, 0x5c, 0x1a, 0x63, 0x12, 0x58, 0xd6, 0x9c, 0xf7,
                                 0xa2, 0xde, 0xf9, 0xde, 0x14, 0,    0,    0,    0,    0,    0,
                                 0,    0,    0,    0,    0,    0,    0,    0,    0,    0x10};

static void ax_set25519(ax_gf r, const ax_gf a)
{
    int i;
    for (i = 0; i < 16; ++i) {
        r[i] = a[i];
    }
}

static void ax_carry(ax_gf o)
{
    int i;
    for (i = 0; i < 16; ++i) {
        int64_t c;
        o[i] += (int64_t)1 << 16;
        c = o[i] >> 16;
        o[(i + 1) * (i < 15)] += c - 1 + 37 * (c - 1) * (i == 15);
        o[i] -= c * 65536;
    }
}

static void ax_select(ax_gf p, ax_gf q, int b)
{
    int64_t c = ~((int64_t)b - 1);
    int i;
    for (i = 0; i < 16; ++i) {
        int64_t t = c & (p[i] ^ q[i]);
        p[i] ^= t;
        q[i] ^= t;
    }
}

static void ax_pack25519(unsigned char *o, const ax_gf n)
{
    ax_gf m, t;
    int i, j;
    ax_set25519(t, n);
    ax_carry(t);
    ax_carry(t);
    ax_carry(t);
    for (j = 0; j < 2; ++j) {
        int b;
        m[0] = t[0] - 0xffed;
        for (i = 1; i < 15; ++i) {
            m[i] = t[i] - 0xffff - ((m[i - 1] >> 16) & 1);
            m[i - 1] &= 0xffff;
        }
        m[15] = t[15] - 0x7fff - ((m[14] >> 16) & 1);
        b = (int)((m[15] >> 16) & 1);
        m[14] &= 0xffff;
        ax_select(t, m, 1 - b);
    }
    for (i = 0; i < 16; ++i) {
        o[2 * i] = (unsigned char)(t[i] & 0xff);
        o[2 * i + 1] = (unsigned char)(t[i] >> 8);
    }
}

static int ax_not_equal25519(const ax_gf a, const ax_gf b)
{
    unsigned char c[32], d[32];
    ax_pack25519(c, a);
    ax_pack25519(d, b);
    return memcmp(c, d, 32) != 0;
}

static unsigned char ax_parity(const ax_gf a)
{
    unsigned char d[32];
    ax_pack25519(d, a);
    return d[0] & 1;
}

static void ax_unpack25519(ax_gf o, const unsigned char *n)
{
    int i;
    for (i = 0; i < 16; ++i) {
        o[i] = n[2 * i] + ((int64_t)n[2 * i + 1] << 8);
    }
    o[15] &= 0x7fff;
}

static void ax_add25519(ax_gf o, const ax_gf a, const ax_gf b)
{
    int i;
    for (i = 0; i < 16; ++i) {
        o[i] = a[i] + b[i];
    }
}

static void ax_sub25519(ax_gf o, const ax_gf a, const ax_gf b)
{
    int i;
    for (i = 0; i < 16; ++i) {
        o[i] = a[i] - b[i];
    }
}

static void ax_mul25519(ax_gf o, const ax_gf a, const ax_gf b)
{
    int64_t t[31];
    int i, j;
    for (i = 0; i < 31; ++i) {
        t[i] = 0;
    }
    for (i = 0; i < 16; ++i) {
        for (j = 0; j < 16; ++j) {
            t[i + j] += a[i] * b[j];
        }
    }
    for (i = 0; i < 15; ++i) {
        t[i] += 38 * t[i + 16];
    }
    for (i = 0; i < 16; ++i) {
        o[i] = t[i];
    }
    ax_carry(o);
    ax_carry(o);
}

static void ax_inverse25519(ax_gf o, const ax_gf input)
{
    ax_gf c;
    int a;
    ax_set25519(c, input);
    for (a = 253; a >= 0; --a) {
        ax_mul25519(c, c, c);
        if (a != 2 && a != 4) {
            ax_mul25519(c, c, input);
        }
    }
    ax_set25519(o, c);
}

static void ax_pow2523(ax_gf o, const ax_gf input)
{
    ax_gf c;
    int a;
    ax_set25519(c, input);
    for (a = 250; a >= 0; --a) {
        ax_mul25519(c, c, c);
        if (a != 1) {
            ax_mul25519(c, c, input);
        }
    }
    ax_set25519(o, c);
}

static void ax_point_add(ax_gf p[4], ax_gf q[4])
{
    ax_gf a, b, c, d, t, e, f, g, h;
    ax_sub25519(a, p[1], p[0]);
    ax_sub25519(t, q[1], q[0]);
    ax_mul25519(a, a, t);
    ax_add25519(b, p[0], p[1]);
    ax_add25519(t, q[0], q[1]);
    ax_mul25519(b, b, t);
    ax_mul25519(c, p[3], q[3]);
    ax_mul25519(c, c, ax_d2);
    ax_mul25519(d, p[2], q[2]);
    ax_add25519(d, d, d);
    ax_sub25519(e, b, a);
    ax_sub25519(f, d, c);
    ax_add25519(g, d, c);
    ax_add25519(h, b, a);
    ax_mul25519(p[0], e, f);
    ax_mul25519(p[1], h, g);
    ax_mul25519(p[2], g, f);
    ax_mul25519(p[3], e, h);
}

static void ax_point_swap(ax_gf p[4], ax_gf q[4], unsigned char b)
{
    int i;
    for (i = 0; i < 4; ++i) {
        ax_select(p[i], q[i], b);
    }
}

static void ax_point_pack(unsigned char *r, ax_gf p[4])
{
    ax_gf tx, ty, zi;
    ax_inverse25519(zi, p[2]);
    ax_mul25519(tx, p[0], zi);
    ax_mul25519(ty, p[1], zi);
    ax_pack25519(r, ty);
    r[31] = (unsigned char)(r[31] ^ (ax_parity(tx) << 7));
}

static void ax_scalar_multiply(ax_gf p[4], ax_gf q[4], const unsigned char *s)
{
    int i;
    ax_set25519(p[0], ax_gf0);
    ax_set25519(p[1], ax_gf1);
    ax_set25519(p[2], ax_gf1);
    ax_set25519(p[3], ax_gf0);
    for (i = 255; i >= 0; --i) {
        unsigned char b = (unsigned char)((s[i / 8] >> (i & 7)) & 1);
        ax_point_swap(p, q, b);
        ax_point_add(q, p);
        ax_point_add(p, p);
        ax_point_swap(p, q, b);
    }
}

static void ax_scalar_base(ax_gf p[4], const unsigned char *s)
{
    ax_gf q[4];
    ax_set25519(q[0], ax_x);
    ax_set25519(q[1], ax_y);
    ax_set25519(q[2], ax_gf1);
    ax_mul25519(q[3], ax_x, ax_y);
    ax_scalar_multiply(p, q, s);
}

static void ax_mod_l(unsigned char *r, int64_t x[64])
{
    int64_t carry;
    int i, j;
    for (i = 63; i >= 32; --i) {
        carry = 0;
        for (j = i - 32; j < i - 12; ++j) {
            x[j] += carry - 16 * x[i] * ax_l[j - (i - 32)];
            carry = (x[j] + 128) >> 8;
            x[j] -= carry * 256;
        }
        x[j] += carry;
        x[i] = 0;
    }
    carry = 0;
    for (j = 0; j < 32; ++j) {
        x[j] += carry - (x[31] >> 4) * ax_l[j];
        carry = x[j] >> 8;
        x[j] &= 255;
    }
    for (j = 0; j < 32; ++j) {
        x[j] -= carry * ax_l[j];
    }
    for (i = 0; i < 32; ++i) {
        x[i + 1] += x[i] >> 8;
        r[i] = (unsigned char)(x[i] & 255);
    }
}

static void ax_reduce(unsigned char *r)
{
    int64_t x[64];
    int i;
    for (i = 0; i < 64; ++i) {
        x[i] = r[i];
    }
    for (i = 0; i < 64; ++i) {
        r[i] = 0;
    }
    ax_mod_l(r, x);
}

static int ax_unpack_negative(ax_gf r[4], const unsigned char p[32])
{
    ax_gf t, check, number, denominator, d2, d4, d6;
    ax_set25519(r[2], ax_gf1);
    ax_unpack25519(r[1], p);
    ax_mul25519(number, r[1], r[1]);
    ax_mul25519(denominator, number, ax_d);
    ax_sub25519(number, number, r[2]);
    ax_add25519(denominator, r[2], denominator);
    ax_mul25519(d2, denominator, denominator);
    ax_mul25519(d4, d2, d2);
    ax_mul25519(d6, d4, d2);
    ax_mul25519(t, d6, number);
    ax_mul25519(t, t, denominator);
    ax_pow2523(t, t);
    ax_mul25519(t, t, number);
    ax_mul25519(t, t, denominator);
    ax_mul25519(t, t, denominator);
    ax_mul25519(r[0], t, denominator);
    ax_mul25519(check, r[0], r[0]);
    ax_mul25519(check, check, denominator);
    if (ax_not_equal25519(check, number)) {
        ax_mul25519(r[0], r[0], ax_i);
    }
    ax_mul25519(check, r[0], r[0]);
    ax_mul25519(check, check, denominator);
    if (ax_not_equal25519(check, number)) {
        return 0;
    }
    if (ax_parity(r[0]) == (p[31] >> 7)) {
        ax_sub25519(r[0], ax_gf0, r[0]);
    }
    ax_mul25519(r[3], r[0], r[1]);
    return 1;
}

static void ax_expand(const unsigned char seed[32], unsigned char d[64])
{
    const void *parts[1];
    size_t lengths[1];
    parts[0] = seed;
    lengths[0] = 32;
    ax_sha512_parts(parts, lengths, 1, d);
    d[0] &= 248;
    d[31] &= 127;
    d[31] |= 64;
}

static void ax_ed25519_public_key(unsigned char public_key[32], const unsigned char seed[32])
{
    unsigned char d[64];
    ax_gf p[4];
    ax_expand(seed, d);
    ax_scalar_base(p, d);
    ax_point_pack(public_key, p);
    ax_wipe(d, sizeof d);
}

static void ax_ed25519_sign(unsigned char signature[64], const unsigned char *message, size_t length,
                     const unsigned char seed[32], const unsigned char public_key[32])
{
    unsigned char d[64], r[64], h[64];
    const void *parts[3];
    size_t lengths[3];
    ax_gf p[4];
    int64_t x[64];
    int i, j;
    ax_expand(seed, d);
    parts[0] = d + 32;
    lengths[0] = 32;
    parts[1] = message;
    lengths[1] = length;
    ax_sha512_parts(parts, lengths, 2, r);
    ax_reduce(r);
    ax_scalar_base(p, r);
    ax_point_pack(signature, p);
    parts[0] = signature;
    lengths[0] = 32;
    parts[1] = public_key;
    lengths[1] = 32;
    parts[2] = message;
    lengths[2] = length;
    ax_sha512_parts(parts, lengths, 3, h);
    ax_reduce(h);
    for (i = 0; i < 64; ++i) {
        x[i] = 0;
    }
    for (i = 0; i < 32; ++i) {
        x[i] = r[i];
    }
    for (i = 0; i < 32; ++i) {
        for (j = 0; j < 32; ++j) {
            x[i + j] += h[i] * (int64_t)d[j];
        }
    }
    ax_mod_l(signature + 32, x);
    ax_wipe(d, sizeof d);
    ax_wipe(r, sizeof r);
    ax_wipe(x, sizeof x);
}

static int ax_ed25519_verify(const unsigned char signature[64], const unsigned char *message, size_t length,
                      const unsigned char public_key[32])
{
    unsigned char h[64], t[32];
    const void *parts[3];
    size_t lengths[3];
    ax_gf p[4], q[4];
    int i;
    for (i = 31; i >= 0; --i) {
        if (signature[32 + i] < ax_l[i]) {
            break;
        }
        if (signature[32 + i] > ax_l[i] || i == 0) {
            return 0;
        }
    }
    if (!ax_unpack_negative(q, public_key)) {
        return 0;
    }
    parts[0] = signature;
    lengths[0] = 32;
    parts[1] = public_key;
    lengths[1] = 32;
    parts[2] = message;
    lengths[2] = length;
    ax_sha512_parts(parts, lengths, 3, h);
    ax_reduce(h);
    ax_scalar_multiply(p, q, h);
    ax_scalar_base(q, signature + 32);
    ax_point_add(p, q);
    ax_point_pack(t, p);
    return memcmp(signature, t, 32) == 0;
}

static const unsigned char ax_spki_prefix[12] = {0x30, 0x2a, 0x30, 0x05, 0x06, 0x03,
                                                 0x2b, 0x65, 0x70, 0x03, 0x21, 0x00};

static int ax_public_key_from_pem(const char *pem, unsigned char public_key[32])
{
    static const char begin[] = "-----BEGIN PUBLIC KEY-----";
    static const char end[] = "-----END PUBLIC KEY-----";
    const char *start, *finish, *cursor;
    char body[128];
    size_t used = 0, length = 0;
    unsigned char *der;
    int valid;
    if (!pem || !(start = strstr(pem, begin)) || !(finish = strstr(start, end))) {
        return 0;
    }
    for (cursor = start + sizeof begin - 1; cursor < finish; ++cursor) {
        if (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' || *cursor == '\n') {
            continue;
        }
        if (used + 1 >= sizeof body) {
            return 0;
        }
        body[used++] = *cursor;
    }
    body[used] = '\0';
    der = ax_unbase64(body, &length);
    valid = der && length == 44 && memcmp(der, ax_spki_prefix, 12) == 0;
    if (valid) {
        memcpy(public_key, der + 12, 32);
    }
    free(der);
    return valid;
}

static char *ax_public_pem(const unsigned char public_key[32])
{
    unsigned char der[44];
    char *body, *pem;
    memcpy(der, ax_spki_prefix, 12);
    memcpy(der + 12, public_key, 32);
    body = ax_base64(der, sizeof der);
    if (!body) {
        return NULL;
    }
    pem = ax_concat("-----BEGIN PUBLIC KEY-----\n", body, "\n-----END PUBLIC KEY-----\n", (const char *)NULL);
    free(body);
    return pem;
}

static void ax_key_id(const unsigned char public_key[32], char id[65])
{
    unsigned char der[44];
    memcpy(der, ax_spki_prefix, 12);
    memcpy(der + 12, public_key, 32);
    ax_sha256_hex(der, sizeof der, id);
}

static int ax_verify_base64(const char *signature, const char *message, size_t length, const unsigned char public_key[32])
{
    size_t size = 0;
    unsigned char *raw = ax_unbase64(signature, &size);
    int valid = raw && size == 64 && ax_ed25519_verify(raw, (const unsigned char *)message, length, public_key);
    free(raw);
    return valid;
}

static int ax_constant_equal(const char *left, const char *right)
{
    size_t length, index;
    unsigned char difference = 0;
    if (!left || !right || (length = strlen(left)) != strlen(right)) {
        return 0;
    }
    for (index = 0; index < length; ++index) {
        difference |= (unsigned char)(left[index] ^ right[index]);
    }
    return difference == 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#include <process.h>
#include <sddl.h>
#include <shellapi.h>
#include <wincrypt.h>
#else
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>
#endif

typedef struct ax_thread_start_data {
    void (*run)(void *);
    void *argument;
} ax_thread_start_data;

#if defined(_WIN32)

static wchar_t *ax_wide(const char *text)
{
    int size;
    wchar_t *output;
    if (!text) {
        return NULL;
    }
    size = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, NULL, 0);
    if (size <= 0) {
        return NULL;
    }
    output = (wchar_t *)malloc((size_t)size * sizeof(wchar_t));
    if (output && MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, output, size) <= 0) {
        free(output);
        output = NULL;
    }
    return output;
}

static char *ax_narrow(const wchar_t *text)
{
    int size;
    char *output;
    if (!text) {
        return NULL;
    }
    size = WideCharToMultiByte(CP_UTF8, 0, text, -1, NULL, 0, NULL, NULL);
    if (size <= 0) {
        return NULL;
    }
    output = (char *)malloc((size_t)size);
    if (output && WideCharToMultiByte(CP_UTF8, 0, text, -1, output, size, NULL, NULL) <= 0) {
        free(output);
        output = NULL;
    }
    return output;
}

static void ax_mutex_init(ax_mutex *mutex)
{
    InitializeCriticalSection(&mutex->section);
    InitializeConditionVariable(&mutex->condition);
}

static void ax_mutex_destroy(ax_mutex *mutex)
{
    DeleteCriticalSection(&mutex->section);
}

static void ax_lock(ax_mutex *mutex)
{
    EnterCriticalSection(&mutex->section);
}

static void ax_unlock(ax_mutex *mutex)
{
    LeaveCriticalSection(&mutex->section);
}

static void ax_wait(ax_mutex *mutex, double seconds)
{
    DWORD milliseconds = seconds <= 0 ? 0 : seconds >= 86400 ? 86400000 : (DWORD)(seconds * 1000);
    SleepConditionVariableCS(&mutex->condition, &mutex->section, milliseconds);
}

static void ax_signal(ax_mutex *mutex)
{
    WakeAllConditionVariable(&mutex->condition);
}

static unsigned __stdcall ax_thread_entry(void *argument)
{
    ax_thread_start_data data = *(ax_thread_start_data *)argument;
    free(argument);
    data.run(data.argument);
    return 0;
}

static int ax_thread_start(ax_thread *thread, void (*run)(void *), void *argument)
{
    ax_thread_start_data *data = (ax_thread_start_data *)malloc(sizeof(ax_thread_start_data));
    uintptr_t handle;
    if (!data) {
        return 0;
    }
    data->run = run;
    data->argument = argument;
    handle = _beginthreadex(NULL, 0, ax_thread_entry, data, 0, NULL);
    if (!handle) {
        free(data);
        return 0;
    }
    thread->handle = (HANDLE)handle;
    return 1;
}

static void ax_thread_join(ax_thread *thread)
{
    if (thread->handle) {
        WaitForSingleObject(thread->handle, INFINITE);
        CloseHandle(thread->handle);
        thread->handle = NULL;
    }
}

static void ax_sleep(double seconds)
{
    if (seconds > 0) {
        Sleep((DWORD)(seconds * 1000));
    }
}

static int64_t ax_wall(void)
{
    FILETIME time;
    ULARGE_INTEGER ticks;
    GetSystemTimeAsFileTime(&time);
    ticks.LowPart = time.dwLowDateTime;
    ticks.HighPart = time.dwHighDateTime;
    return (int64_t)(ticks.QuadPart / 10000) - (int64_t)11644473600000LL;
}

static double ax_monotonic(void)
{
    static LARGE_INTEGER frequency;
    LARGE_INTEGER counter;
    if (!frequency.QuadPart) {
        QueryPerformanceFrequency(&frequency);
    }
    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart / (double)frequency.QuadPart;
}

static char *ax_system_id(void)
{
    HANDLE token = NULL;
    DWORD size = 0;
    TOKEN_USER *user;
    char *text = NULL;
    char *result = NULL;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        return NULL;
    }
    GetTokenInformation(token, TokenUser, NULL, 0, &size);
    user = size ? (TOKEN_USER *)malloc(size) : NULL;
    if (user && GetTokenInformation(token, TokenUser, user, size, &size) && ConvertSidToStringSidA(user->User.Sid, &text)) {
        result = ax_strdup(text);
        LocalFree(text);
    }
    free(user);
    CloseHandle(token);
    return result;
}

static char *ax_storage_directory(void)
{
    wchar_t base[MAX_PATH * 2];
    DWORD size = GetEnvironmentVariableW(L"LOCALAPPDATA", base, (DWORD)(sizeof base / sizeof base[0]));
    char *narrow;
    char *path;
    if (size == 0 || size >= sizeof base / sizeof base[0]) {
        return NULL;
    }
    narrow = ax_narrow(base);
    path = narrow ? ax_concat(narrow, "\\AuthlyX\\v3", (const char *)NULL) : NULL;
    free(narrow);
    return path;
}

static void ax_device_text(ax_buffer *output, const char *text, size_t length)
{
    size_t index, start = 0, end;
    ax_buffer clean;
    char *value;
    ax_buffer_init(&clean);
    for (index = 0; index < length; ++index) {
        char c = text[index];
        if (c >= ' ' && c <= '~' && !strchr("\"<>&\\", c)) {
            ax_buffer_char(&clean, c);
        }
    }
    value = ax_buffer_finish(&clean, &end);
    if (!value) {
        return;
    }
    while (start < end && value[start] == ' ') {
        start++;
    }
    while (end > start && value[end - 1] == ' ') {
        end--;
    }
    if (end - start > 100) {
        end = start + 100;
    }
    ax_buffer_append(output, value + start, end - start);
    free(value);
}

static char *ax_clean(const char *text, size_t length)
{
    ax_buffer buffer;
    ax_buffer_init(&buffer);
    ax_device_text(&buffer, text, length);
    return ax_buffer_finish(&buffer, NULL);
}

static const char *ax_chassis(unsigned char value)
{
    switch (value & 0x7F) {
    case 8:
    case 9:
    case 10:
    case 14:
    case 31:
    case 32:
        return "Windows laptop";
    case 30:
        return "Windows tablet";
    case 17:
    case 23:
    case 28:
    case 29:
        return "Windows server";
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 13:
    case 15:
    case 16:
    case 24:
    case 35:
    case 36:
        return "Windows desktop";
    default:
        return "Windows";
    }
}

static void ax_firmware(authlyx_value *device)
{
    UINT size = GetSystemFirmwareTable(0x52534D42, 0, NULL, 0);
    unsigned char *data;
    size_t position = 8, finish;
    const char *kind = "Windows";
    char *baseboard = NULL;
    char uuid[37];
    uuid[0] = '\0';
    if (size <= 8) {
        return;
    }
    data = (unsigned char *)malloc(size);
    if (!data || GetSystemFirmwareTable(0x52534D42, 0, data, size) != size) {
        free(data);
        return;
    }
    finish = 8 + ((size_t)data[4] | ((size_t)data[5] << 8) | ((size_t)data[6] << 16) | ((size_t)data[7] << 24));
    if (finish > size) {
        finish = size;
    }
    while (position + 4 <= finish) {
        unsigned char table = data[position];
        unsigned char header = data[position + 1];
        size_t strings, end;
        if (header < 4 || position + header > finish) {
            break;
        }
        strings = position + header;
        end = strings;
        while (end + 1 < finish && !(data[end] == 0 && data[end + 1] == 0)) {
            end++;
        }
        if (table == 1 && header >= 0x18) {
            const unsigned char *raw = data + position + 8;
            snprintf(uuid, sizeof uuid, "%02X%02X%02X%02X-%02X%02X-%02X%02X-%02X%02X-%02X%02X%02X%02X%02X%02X", raw[3], raw[2],
                     raw[1], raw[0], raw[5], raw[4], raw[7], raw[6], raw[8], raw[9], raw[10], raw[11], raw[12], raw[13],
                     raw[14], raw[15]);
        } else if (table == 2 && header >= 8 && !baseboard) {
            unsigned char wanted = data[position + 7];
            size_t cursor = strings;
            unsigned char number = 1;
            while (wanted && cursor < end && number < wanted) {
                cursor += strlen((const char *)data + cursor) + 1;
                number++;
            }
            if (wanted && cursor < end) {
                baseboard = ax_clean((const char *)data + cursor, strlen((const char *)data + cursor));
            }
        } else if (table == 3 && header >= 6) {
            kind = ax_chassis(data[position + 5]);
        }
        position = end + 2;
        if (table == 127) {
            break;
        }
    }
    ax_set(device, "type", ax_string(kind));
    ax_set(device, "baseboard", ax_string(baseboard ? baseboard : ""));
    ax_set(device, "uuid", ax_string(uuid));
    free(baseboard);
    free(data);
}

static authlyx_value *ax_device(void)
{
    wchar_t name[MAX_COMPUTERNAME_LENGTH + 1];
    DWORD size = MAX_COMPUTERNAME_LENGTH + 1;
    authlyx_value *device = ax_object();
    char *narrow = NULL;
    char *clean;
    if (!device) {
        return NULL;
    }
    if (GetComputerNameW(name, &size)) {
        narrow = ax_narrow(name);
    }
    clean = ax_clean(narrow ? narrow : "", narrow ? strlen(narrow) : 0);
    ax_set(device, "name", ax_string(clean ? clean : ""));
    ax_set(device, "type", ax_string("Windows"));
    ax_set(device, "baseboard", ax_string(""));
    ax_set(device, "uuid", ax_string(""));
    free(narrow);
    free(clean);
    ax_firmware(device);
    return device;
}

typedef struct ax_prompt {
    wchar_t *title;
    wchar_t *body;
    wchar_t *url;
} ax_prompt;

static void ax_prompt_run(void *argument)
{
    ax_prompt *prompt = (ax_prompt *)argument;
    UINT flags = (prompt->url ? MB_YESNO : MB_OK) | MB_ICONINFORMATION | MB_SETFOREGROUND | MB_TOPMOST;
    if (MessageBoxW(NULL, prompt->body, prompt->title, flags) == IDYES && prompt->url) {
        ShellExecuteW(NULL, L"open", prompt->url, NULL, NULL, SW_SHOWNORMAL);
    }
    free(prompt->title);
    free(prompt->body);
    free(prompt->url);
    free(prompt);
}

static void ax_show_update(const char *title, const char *body, const char *url, int wait)
{
    ax_prompt *prompt = (ax_prompt *)calloc(1, sizeof(ax_prompt));
    ax_thread thread;
    if (!prompt) {
        return;
    }
    prompt->title = ax_wide(title);
    prompt->body = ax_wide(body);
    prompt->url = url && *url ? ax_wide(url) : NULL;
    if (!prompt->title || !prompt->body) {
        free(prompt->title);
        free(prompt->body);
        free(prompt->url);
        free(prompt);
        return;
    }
    if (wait) {
        ax_prompt_run(prompt);
        return;
    }
    if (ax_thread_start(&thread, ax_prompt_run, prompt)) {
        CloseHandle(thread.handle);
    } else {
        ax_prompt_run(prompt);
    }
}

static int ax_make_directory(const char *path)
{
    wchar_t *wide = ax_wide(path);
    size_t length, index;
    DWORD attributes;
    if (!wide) {
        return 0;
    }
    length = wcslen(wide);
    for (index = 1; index <= length; ++index) {
        wchar_t saved = wide[index];
        wchar_t previous = wide[index - 1];
        if ((saved == 0 || saved == L'\\' || saved == L'/') && previous != L':' && previous != L'\\' && previous != L'/') {
            wide[index] = 0;
            CreateDirectoryW(wide, NULL);
            wide[index] = saved;
        }
    }
    attributes = GetFileAttributesW(wide);
    free(wide);
    return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
}

static int ax_read_file(const char *path, char **data, size_t *length)
{
    wchar_t *wide = ax_wide(path);
    HANDLE file;
    LARGE_INTEGER size;
    DWORD read = 0;
    char *buffer;
    *data = NULL;
    *length = 0;
    if (!wide) {
        return -1;
    }
    file = CreateFileW(wide, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    free(wide);
    if (file == INVALID_HANDLE_VALUE) {
        DWORD error = GetLastError();
        return error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND ? 0 : -1;
    }
    if (!GetFileSizeEx(file, &size) || size.QuadPart > AX_FILE_LIMIT) {
        CloseHandle(file);
        return -1;
    }
    buffer = (char *)malloc((size_t)size.QuadPart + 1);
    if (!buffer || (size.QuadPart && (!ReadFile(file, buffer, (DWORD)size.QuadPart, &read, NULL) || read != size.QuadPart))) {
        free(buffer);
        CloseHandle(file);
        return -1;
    }
    CloseHandle(file);
    buffer[size.QuadPart] = '\0';
    *data = buffer;
    *length = (size_t)size.QuadPart;
    return 1;
}

static int ax_write_file(const char *path, const char *data, size_t length)
{
    unsigned char suffix[8];
    char hex[17];
    char *temporary;
    wchar_t *wide_temporary, *wide_path;
    HANDLE file;
    DWORD written = 0;
    int ok = 0;
    if (!ax_random(suffix, sizeof suffix)) {
        return 0;
    }
    ax_hex(suffix, sizeof suffix, hex);
    temporary = ax_concat(path, ".", hex, ".tmp", (const char *)NULL);
    wide_temporary = ax_wide(temporary);
    wide_path = ax_wide(path);
    free(temporary);
    if (wide_temporary && wide_path) {
        file = CreateFileW(wide_temporary, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
        if (file != INVALID_HANDLE_VALUE) {
            ok = (length == 0 || (WriteFile(file, data, (DWORD)length, &written, NULL) && written == length)) &&
                 FlushFileBuffers(file);
            CloseHandle(file);
            ok = ok && MoveFileExW(wide_temporary, wide_path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
            if (!ok) {
                DeleteFileW(wide_temporary);
            }
        }
    }
    free(wide_temporary);
    free(wide_path);
    return ok;
}

static int ax_remove_file(const char *path)
{
    wchar_t *wide = ax_wide(path);
    int ok;
    if (!wide) {
        return 0;
    }
    ok = DeleteFileW(wide) || GetLastError() == ERROR_FILE_NOT_FOUND || GetLastError() == ERROR_PATH_NOT_FOUND;
    free(wide);
    return ok;
}

static int ax_protect(const char *entropy, const char *data, size_t length, int protect, char **output, size_t *output_length)
{
    DATA_BLOB input, salt, result;
    BOOL ok;
    input.cbData = (DWORD)length;
    input.pbData = (BYTE *)data;
    salt.cbData = (DWORD)strlen(entropy);
    salt.pbData = (BYTE *)entropy;
    result.cbData = 0;
    result.pbData = NULL;
    ok = protect ? CryptProtectData(&input, NULL, &salt, NULL, NULL, CRYPTPROTECT_UI_FORBIDDEN, &result)
                 : CryptUnprotectData(&input, NULL, &salt, NULL, NULL, CRYPTPROTECT_UI_FORBIDDEN, &result);
    if (!ok) {
        return 0;
    }
    *output = ax_strndup((const char *)result.pbData, result.cbData);
    *output_length = result.cbData;
    ax_wipe(result.pbData, result.cbData);
    LocalFree(result.pbData);
    return *output != NULL;
}

#else

static void ax_mutex_init(ax_mutex *mutex)
{
    pthread_mutexattr_t attributes;
    pthread_mutexattr_init(&attributes);
    pthread_mutexattr_settype(&attributes, PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_init(&mutex->mutex, &attributes);
    pthread_mutexattr_destroy(&attributes);
    pthread_cond_init(&mutex->condition, NULL);
}

static void ax_mutex_destroy(ax_mutex *mutex)
{
    pthread_cond_destroy(&mutex->condition);
    pthread_mutex_destroy(&mutex->mutex);
}

static void ax_lock(ax_mutex *mutex)
{
    pthread_mutex_lock(&mutex->mutex);
}

static void ax_unlock(ax_mutex *mutex)
{
    pthread_mutex_unlock(&mutex->mutex);
}

static void ax_wait(ax_mutex *mutex, double seconds)
{
    struct timespec deadline;
    struct timeval now;
    long nanoseconds;
    gettimeofday(&now, NULL);
    if (seconds < 0) {
        seconds = 0;
    }
    if (seconds > 86400) {
        seconds = 86400;
    }
    deadline.tv_sec = now.tv_sec + (time_t)seconds;
    nanoseconds = (long)now.tv_usec * 1000 + (long)((seconds - (double)(long)seconds) * 1e9);
    deadline.tv_sec += nanoseconds / 1000000000L;
    deadline.tv_nsec = nanoseconds % 1000000000L;
    pthread_cond_timedwait(&mutex->condition, &mutex->mutex, &deadline);
}

static void ax_signal(ax_mutex *mutex)
{
    pthread_cond_broadcast(&mutex->condition);
}

static void *ax_thread_entry(void *argument)
{
    ax_thread_start_data data = *(ax_thread_start_data *)argument;
    free(argument);
    data.run(data.argument);
    return NULL;
}

static int ax_thread_start(ax_thread *thread, void (*run)(void *), void *argument)
{
    ax_thread_start_data *data = (ax_thread_start_data *)malloc(sizeof(ax_thread_start_data));
    if (!data) {
        return 0;
    }
    data->run = run;
    data->argument = argument;
    if (pthread_create(&thread->handle, NULL, ax_thread_entry, data) != 0) {
        free(data);
        thread->started = 0;
        return 0;
    }
    thread->started = 1;
    return 1;
}

static void ax_thread_join(ax_thread *thread)
{
    if (thread->started) {
        pthread_join(thread->handle, NULL);
        thread->started = 0;
    }
}

static void ax_sleep(double seconds)
{
    struct timespec delay;
    if (seconds <= 0) {
        return;
    }
    delay.tv_sec = (time_t)seconds;
    delay.tv_nsec = (long)((seconds - (double)delay.tv_sec) * 1e9);
    while (nanosleep(&delay, &delay) != 0 && errno == EINTR) {
    }
}

static int64_t ax_wall(void)
{
    struct timeval now;
    gettimeofday(&now, NULL);
    return (int64_t)now.tv_sec * 1000 + now.tv_usec / 1000;
}

static double ax_monotonic(void)
{
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return (double)now.tv_sec + (double)now.tv_nsec / 1e9;
}

static char *ax_system_id(void)
{
    return NULL;
}

static char *ax_storage_directory(void)
{
    return NULL;
}

static authlyx_value *ax_device(void)
{
    char name[256];
    authlyx_value *device = ax_object();
    size_t index, length;
    ax_buffer clean;
    char *text;
    if (!device) {
        return NULL;
    }
    if (gethostname(name, sizeof name) != 0) {
        name[0] = '\0';
    }
    name[sizeof name - 1] = '\0';
    ax_buffer_init(&clean);
    length = strlen(name);
    for (index = 0; index < length && clean.length < 100; ++index) {
        if (name[index] >= ' ' && name[index] <= '~' && !strchr("\"<>&\\", name[index])) {
            ax_buffer_char(&clean, name[index]);
        }
    }
    text = ax_buffer_finish(&clean, NULL);
    ax_set(device, "name", ax_string(text ? text : ""));
    ax_set(device, "type", ax_string(""));
    ax_set(device, "baseboard", ax_string(""));
    ax_set(device, "uuid", ax_string(""));
    free(text);
    return device;
}

static void ax_show_update(const char *title, const char *body, const char *url, int wait)
{
    (void)title;
    (void)body;
    (void)url;
    (void)wait;
}

static int ax_make_directory(const char *path)
{
    char *copy = ax_strdup(path);
    char *cursor;
    struct stat status;
    if (!copy) {
        return 0;
    }
    for (cursor = copy + 1; *cursor; ++cursor) {
        if (*cursor == '/') {
            *cursor = '\0';
            if (mkdir(copy, 0700) != 0 && errno != EEXIST) {
                free(copy);
                return 0;
            }
            *cursor = '/';
        }
    }
    if (mkdir(copy, 0700) != 0 && errno != EEXIST) {
        free(copy);
        return 0;
    }
    free(copy);
    return stat(path, &status) == 0 && S_ISDIR(status.st_mode);
}

static int ax_read_file(const char *path, char **data, size_t *length)
{
    int descriptor = open(path, O_RDONLY);
    struct stat status;
    char *buffer;
    size_t used = 0;
    *data = NULL;
    *length = 0;
    if (descriptor < 0) {
        return errno == ENOENT ? 0 : -1;
    }
    if (fstat(descriptor, &status) != 0 || status.st_size > AX_FILE_LIMIT) {
        close(descriptor);
        return -1;
    }
    buffer = (char *)malloc((size_t)status.st_size + 1);
    if (!buffer) {
        close(descriptor);
        return -1;
    }
    while (used < (size_t)status.st_size) {
        ssize_t count = read(descriptor, buffer + used, (size_t)status.st_size - used);
        if (count <= 0) {
            if (count < 0 && errno == EINTR) {
                continue;
            }
            break;
        }
        used += (size_t)count;
    }
    close(descriptor);
    if (used != (size_t)status.st_size) {
        free(buffer);
        return -1;
    }
    buffer[used] = '\0';
    *data = buffer;
    *length = used;
    return 1;
}

static int ax_write_file(const char *path, const char *data, size_t length)
{
    unsigned char suffix[8];
    char hex[17];
    char *temporary;
    int descriptor;
    size_t written = 0;
    int ok;
    if (!ax_random(suffix, sizeof suffix)) {
        return 0;
    }
    ax_hex(suffix, sizeof suffix, hex);
    temporary = ax_concat(path, ".", hex, ".tmp", (const char *)NULL);
    if (!temporary) {
        return 0;
    }
    descriptor = open(temporary, O_WRONLY | O_CREAT | O_EXCL, 0600);
    if (descriptor < 0) {
        free(temporary);
        return 0;
    }
    while (written < length) {
        ssize_t count = write(descriptor, data + written, length - written);
        if (count <= 0) {
            if (count < 0 && errno == EINTR) {
                continue;
            }
            break;
        }
        written += (size_t)count;
    }
    ok = written == length && fsync(descriptor) == 0;
    ok = close(descriptor) == 0 && ok;
    ok = ok && rename(temporary, path) == 0;
    if (!ok) {
        unlink(temporary);
    }
    free(temporary);
    return ok;
}

static int ax_remove_file(const char *path)
{
    return unlink(path) == 0 || errno == ENOENT;
}

static int ax_protect(const char *entropy, const char *data, size_t length, int protect, char **output, size_t *output_length)
{
    (void)entropy;
    (void)data;
    (void)length;
    (void)protect;
    *output = NULL;
    *output_length = 0;
    return 0;
}

#endif

static int64_t ax_http_date(const char *text)
{
    static const char months[] = "JanFebMarAprMayJunJulAugSepOctNovDec";
    char month[4], iso[32];
    const char *found;
    int64_t milliseconds;
    int index;
    if (!text || strlen(text) != 29 || text[3] != ',' || text[4] != ' ' || text[7] != ' ' || text[11] != ' ' ||
        text[16] != ' ' || text[25] != ' ' || strcmp(text + 26, "GMT") != 0) {
        return -1;
    }
    memcpy(month, text + 8, 3);
    month[3] = '\0';
    found = strstr(months, month);
    if (!found || (found - months) % 3 != 0) {
        return -1;
    }
    index = (int)((found - months) / 3) + 1;
    memcpy(iso, text + 12, 4);
    iso[4] = '-';
    iso[5] = (char)('0' + index / 10);
    iso[6] = (char)('0' + index % 10);
    iso[7] = '-';
    memcpy(iso + 8, text + 5, 2);
    iso[10] = 'T';
    memcpy(iso + 11, text + 17, 8);
    iso[19] = 'Z';
    iso[20] = '\0';
    return ax_parse_time(iso, &milliseconds) ? milliseconds : -1;
}

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32) && !defined(AUTHLYX_USE_CURL)

#include <winhttp.h>

struct ax_http {
    HINTERNET session;
};

static wchar_t *ax_http_wide(const char *text, size_t length)
{
    int size = MultiByteToWideChar(CP_UTF8, 0, text, (int)length, NULL, 0);
    wchar_t *output = (wchar_t *)malloc(((size_t)size + 1) * sizeof(wchar_t));
    if (!output) {
        return NULL;
    }
    if (size) {
        MultiByteToWideChar(CP_UTF8, 0, text, (int)length, output, size);
    }
    output[size] = 0;
    return output;
}

static ax_http *ax_http_create(const char *ca_bundle)
{
    ax_http *http = (ax_http *)calloc(1, sizeof(ax_http));
    DWORD protocols = WINHTTP_FLAG_SECURE_PROTOCOL_TLS1_2 | 0x00002000;
    (void)ca_bundle;
    if (!http) {
        return NULL;
    }
    http->session = WinHttpOpen(L"AuthlyX-C/3.1", 4, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!http->session) {
        http->session = WinHttpOpen(L"AuthlyX-C/3.1", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME,
                                    WINHTTP_NO_PROXY_BYPASS, 0);
    }
    if (!http->session) {
        free(http);
        return NULL;
    }
    if (!WinHttpSetOption(http->session, WINHTTP_OPTION_SECURE_PROTOCOLS, &protocols, sizeof protocols)) {
        protocols = WINHTTP_FLAG_SECURE_PROTOCOL_TLS1_2;
        WinHttpSetOption(http->session, WINHTTP_OPTION_SECURE_PROTOCOLS, &protocols, sizeof protocols);
    }
    return http;
}

static void ax_http_destroy(ax_http *http)
{
    if (http) {
        WinHttpCloseHandle(http->session);
        free(http);
    }
}

typedef struct ax_watch {
    CRITICAL_SECTION lock;
    HINTERNET request;
    int fired;
} ax_watch;

static VOID CALLBACK ax_watch_fire(PVOID context, BOOLEAN timer)
{
    ax_watch *watch = (ax_watch *)context;
    (void)timer;
    EnterCriticalSection(&watch->lock);
    watch->fired = 1;
    if (watch->request) {
        WinHttpCloseHandle(watch->request);
        watch->request = NULL;
    }
    LeaveCriticalSection(&watch->lock);
}

static int ax_http_failure(ax_watch *watch)
{
    DWORD error = GetLastError();
    int fired;
    EnterCriticalSection(&watch->lock);
    fired = watch->fired;
    LeaveCriticalSection(&watch->lock);
    return fired || error == ERROR_WINHTTP_TIMEOUT ? AX_HTTP_TIMEOUT : AX_HTTP_FAILED;
}

static int ax_http_post(ax_http *http, const char *url, const char *const *headers, size_t header_count, const char *body,
                 size_t length, double timeout, ax_reply *reply)
{
    URL_COMPONENTS parts;
    wchar_t *wide_url = ax_http_wide(url, strlen(url));
    wchar_t *host = NULL, *path = NULL, *head = NULL;
    HINTERNET connection = NULL, request = NULL;
    HANDLE timer = NULL;
    ax_watch watch;
    ax_buffer lines, received;
    DWORD status = 0, size = sizeof status, policy = WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
    wchar_t retry[256];
    char chunk[16384];
    int limit, result = AX_HTTP_FAILED;
    size_t index;
    memset(reply, 0, sizeof *reply);
    InitializeCriticalSection(&watch.lock);
    watch.request = NULL;
    watch.fired = 0;
    ax_buffer_init(&lines);
    ax_buffer_init(&received);
    memset(&parts, 0, sizeof parts);
    parts.dwStructSize = sizeof parts;
    parts.dwHostNameLength = (DWORD)-1;
    parts.dwUrlPathLength = (DWORD)-1;
    parts.dwExtraInfoLength = (DWORD)-1;
    if (!wide_url || !WinHttpCrackUrl(wide_url, 0, 0, &parts)) {
        goto done;
    }
    host = (wchar_t *)malloc(((size_t)parts.dwHostNameLength + 1) * sizeof(wchar_t));
    path = (wchar_t *)malloc(((size_t)parts.dwUrlPathLength + parts.dwExtraInfoLength + 1) * sizeof(wchar_t));
    if (!host || !path) {
        goto done;
    }
    memcpy(host, parts.lpszHostName, parts.dwHostNameLength * sizeof(wchar_t));
    host[parts.dwHostNameLength] = 0;
    memcpy(path, parts.lpszUrlPath, parts.dwUrlPathLength * sizeof(wchar_t));
    memcpy(path + parts.dwUrlPathLength, parts.lpszExtraInfo, parts.dwExtraInfoLength * sizeof(wchar_t));
    path[parts.dwUrlPathLength + parts.dwExtraInfoLength] = 0;
    for (index = 0; index < header_count; ++index) {
        ax_buffer_text(&lines, headers[index]);
        ax_buffer_text(&lines, "\r\n");
    }
    if (lines.failed || !(head = ax_http_wide(lines.data ? lines.data : "", lines.length))) {
        goto done;
    }
    connection = WinHttpConnect(http->session, host, parts.nPort, 0);
    if (!connection) {
        result = ax_http_failure(&watch);
        goto done;
    }
    request = WinHttpOpenRequest(connection, L"POST", path, NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                                 parts.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0);
    if (!request) {
        result = ax_http_failure(&watch);
        goto done;
    }
    WinHttpSetOption(request, WINHTTP_OPTION_REDIRECT_POLICY, &policy, sizeof policy);
    limit = timeout <= 0.001 ? 1 : timeout > 600 ? 600000 : (int)(timeout * 1000);
    WinHttpSetTimeouts(request, limit, limit, limit, limit);
    watch.request = request;
    if (!CreateTimerQueueTimer(&timer, NULL, ax_watch_fire, &watch, (DWORD)limit, 0, WT_EXECUTEONLYONCE)) {
        timer = NULL;
        goto done;
    }
    if (!WinHttpSendRequest(request, head, (DWORD)-1, (LPVOID)body, (DWORD)length, (DWORD)length, 0) ||
        !WinHttpReceiveResponse(request, NULL) ||
        !WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX,
                             &status, &size, WINHTTP_NO_HEADER_INDEX)) {
        result = ax_http_failure(&watch);
        goto done;
    }
    reply->status = (long)status;
    size = sizeof retry;
    if (WinHttpQueryHeaders(request, WINHTTP_QUERY_CUSTOM, L"Retry-After", retry, &size, WINHTTP_NO_HEADER_INDEX)) {
        int bytes = WideCharToMultiByte(CP_UTF8, 0, retry, (int)(size / sizeof(wchar_t)), chunk, (int)sizeof chunk - 1, NULL, NULL);
        if (bytes > 0) {
            reply->retry_after = ax_strndup(chunk, (size_t)bytes);
        }
    }
    for (;;) {
        DWORD read = 0;
        if (!WinHttpReadData(request, chunk, sizeof chunk, &read)) {
            result = ax_http_failure(&watch);
            goto done;
        }
        if (!read) {
            break;
        }
        if (received.length + read > AX_RESPONSE_LIMIT) {
            reply->too_large = 1;
            break;
        }
        ax_buffer_append(&received, chunk, read);
    }
    reply->body = ax_buffer_finish(&received, &reply->length);
    result = reply->body ? AX_HTTP_OK : AX_HTTP_FAILED;
done:
    if (timer) {
        DeleteTimerQueueTimer(NULL, timer, INVALID_HANDLE_VALUE);
    }
    EnterCriticalSection(&watch.lock);
    if (watch.fired && result == AX_HTTP_OK) {
        result = AX_HTTP_TIMEOUT;
    }
    if (watch.request) {
        WinHttpCloseHandle(watch.request);
    } else if (request && !watch.fired) {
        WinHttpCloseHandle(request);
    }
    LeaveCriticalSection(&watch.lock);
    DeleteCriticalSection(&watch.lock);
    if (connection) {
        WinHttpCloseHandle(connection);
    }
    ax_buffer_release(&lines);
    ax_buffer_release(&received);
    free(wide_url);
    free(host);
    free(path);
    free(head);
    if (result != AX_HTTP_OK) {
        ax_reply_release(reply);
    }
    return result;
}

#else

#include <curl/curl.h>

struct ax_http {
    char *ca_bundle;
};

typedef struct ax_transfer {
    ax_buffer body;
    ax_reply *reply;
} ax_transfer;

static ax_http *ax_http_create(const char *ca_bundle)
{
    static int initialized = 0;
    ax_http *http = (ax_http *)calloc(1, sizeof(ax_http));
    if (!http) {
        return NULL;
    }
    if (!initialized) {
        if (curl_global_init(CURL_GLOBAL_DEFAULT) != CURLE_OK) {
            free(http);
            return NULL;
        }
        initialized = 1;
    }
    if (ca_bundle && *ca_bundle) {
        http->ca_bundle = ax_strdup(ca_bundle);
        if (!http->ca_bundle) {
            free(http);
            return NULL;
        }
    }
    return http;
}

static void ax_http_destroy(ax_http *http)
{
    if (http) {
        free(http->ca_bundle);
        free(http);
    }
}

static size_t ax_http_write(char *data, size_t size, size_t count, void *context)
{
    ax_transfer *transfer = (ax_transfer *)context;
    size_t length = size * count;
    if (transfer->body.length + length > AX_RESPONSE_LIMIT) {
        transfer->reply->too_large = 1;
        return 0;
    }
    ax_buffer_append(&transfer->body, data, length);
    return transfer->body.failed ? 0 : length;
}

static size_t ax_http_header(char *data, size_t size, size_t count, void *context)
{
    ax_transfer *transfer = (ax_transfer *)context;
    size_t length = size * count;
    static const char name[] = "retry-after:";
    size_t index;
    if (length > sizeof name - 1) {
        for (index = 0; index < sizeof name - 1; ++index) {
            if (tolower((unsigned char)data[index]) != name[index]) {
                return length;
            }
        }
        index = sizeof name - 1;
        while (index < length && (data[index] == ' ' || data[index] == '\t')) {
            index++;
        }
        while (length > index && (data[length - 1] == '\r' || data[length - 1] == '\n' || data[length - 1] == ' ')) {
            length--;
        }
        free(transfer->reply->retry_after);
        transfer->reply->retry_after = ax_strndup(data + index, length - index);
    }
    return size * count;
}

static int ax_http_post(ax_http *http, const char *url, const char *const *headers, size_t header_count, const char *body,
                 size_t length, double timeout, ax_reply *reply)
{
    CURL *handle = curl_easy_init();
    struct curl_slist *list = NULL;
    ax_transfer transfer;
    CURLcode code;
    long status = 0;
    size_t index;
    int result = AX_HTTP_FAILED;
    memset(reply, 0, sizeof *reply);
    ax_buffer_init(&transfer.body);
    transfer.reply = reply;
    if (!handle) {
        return AX_HTTP_FAILED;
    }
    for (index = 0; index < header_count; ++index) {
        struct curl_slist *next = curl_slist_append(list, headers[index]);
        if (!next) {
            goto done;
        }
        list = next;
    }
    list = curl_slist_append(list, "Expect:");
    curl_easy_setopt(handle, CURLOPT_URL, url);
    curl_easy_setopt(handle, CURLOPT_POST, 1L);
    curl_easy_setopt(handle, CURLOPT_POSTFIELDS, body);
    curl_easy_setopt(handle, CURLOPT_POSTFIELDSIZE_LARGE, (curl_off_t)length);
    curl_easy_setopt(handle, CURLOPT_HTTPHEADER, list);
    curl_easy_setopt(handle, CURLOPT_FOLLOWLOCATION, 0L);
    curl_easy_setopt(handle, CURLOPT_NOSIGNAL, 1L);
    curl_easy_setopt(handle, CURLOPT_TIMEOUT_MS, (long)(timeout <= 0.001 ? 1 : timeout * 1000));
    curl_easy_setopt(handle, CURLOPT_USERAGENT, "AuthlyX-C/3.1");
    curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, ax_http_write);
    curl_easy_setopt(handle, CURLOPT_WRITEDATA, &transfer);
    curl_easy_setopt(handle, CURLOPT_HEADERFUNCTION, ax_http_header);
    curl_easy_setopt(handle, CURLOPT_HEADERDATA, &transfer);
    curl_easy_setopt(handle, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(handle, CURLOPT_SSL_VERIFYHOST, 2L);
#if LIBCURL_VERSION_NUM >= 0x075500
    curl_easy_setopt(handle, CURLOPT_PROTOCOLS_STR, "https,http");
#else
    curl_easy_setopt(handle, CURLOPT_PROTOCOLS, (long)(CURLPROTO_HTTPS | CURLPROTO_HTTP));
#endif
    if (http->ca_bundle) {
        curl_easy_setopt(handle, CURLOPT_CAINFO, http->ca_bundle);
    }
#if defined(_WIN32) && defined(CURLSSLOPT_NATIVE_CA)
    else {
        curl_easy_setopt(handle, CURLOPT_SSL_OPTIONS, (long)CURLSSLOPT_NATIVE_CA);
    }
#endif
    code = curl_easy_perform(handle);
    curl_easy_getinfo(handle, CURLINFO_RESPONSE_CODE, &status);
    reply->status = status;
    if (code == CURLE_OK || (reply->too_large && status)) {
        reply->body = ax_buffer_finish(&transfer.body, &reply->length);
        result = reply->body ? AX_HTTP_OK : AX_HTTP_FAILED;
    } else if (code == CURLE_OPERATION_TIMEDOUT) {
        result = AX_HTTP_TIMEOUT;
    }
done:
    curl_slist_free_all(list);
    curl_easy_cleanup(handle);
    ax_buffer_release(&transfer.body);
    if (result != AX_HTTP_OK) {
        ax_reply_release(reply);
    }
    return result;
}

#endif

static void ax_reply_release(ax_reply *reply)
{
    if (reply) {
        free(reply->body);
        free(reply->retry_after);
        memset(reply, 0, sizeof *reply);
    }
}

#include <stdlib.h>
#include <string.h>

typedef struct ax_memory_entry {
    char *name;
    char *value;
    size_t length;
    struct ax_memory_entry *next;
} ax_memory_entry;

typedef struct ax_memory_store {
    ax_mutex mutex;
    ax_memory_entry *entries;
} ax_memory_store;

typedef struct ax_file_store {
    char *directory;
    int protect;
} ax_file_store;

static void ax_entry_free(ax_memory_entry *entry)
{
    free(entry->name);
    if (entry->value) {
        ax_wipe(entry->value, entry->length);
        free(entry->value);
    }
    free(entry);
}

static int ax_memory_load(void *context, const char *name, char **value, size_t *length)
{
    ax_memory_store *store = (ax_memory_store *)context;
    ax_memory_entry *entry;
    int result = 0;
    ax_lock(&store->mutex);
    for (entry = store->entries; entry; entry = entry->next) {
        if (strcmp(entry->name, name) == 0) {
            *value = ax_strndup(entry->value, entry->length);
            *length = entry->length;
            result = *value ? 1 : -1;
            break;
        }
    }
    ax_unlock(&store->mutex);
    return result;
}

static int ax_memory_save(void *context, const char *name, const char *value, size_t length)
{
    ax_memory_store *store = (ax_memory_store *)context;
    ax_memory_entry *entry;
    char *copy = ax_strndup(value, length);
    if (!copy) {
        return 0;
    }
    ax_lock(&store->mutex);
    for (entry = store->entries; entry; entry = entry->next) {
        if (strcmp(entry->name, name) == 0) {
            ax_wipe(entry->value, entry->length);
            free(entry->value);
            entry->value = copy;
            entry->length = length;
            ax_unlock(&store->mutex);
            return 1;
        }
    }
    entry = (ax_memory_entry *)calloc(1, sizeof(ax_memory_entry));
    if (!entry || !(entry->name = ax_strdup(name))) {
        free(entry);
        free(copy);
        ax_unlock(&store->mutex);
        return 0;
    }
    entry->value = copy;
    entry->length = length;
    entry->next = store->entries;
    store->entries = entry;
    ax_unlock(&store->mutex);
    return 1;
}

static int ax_memory_remove(void *context, const char *name)
{
    ax_memory_store *store = (ax_memory_store *)context;
    ax_memory_entry **link;
    ax_lock(&store->mutex);
    for (link = &store->entries; *link; link = &(*link)->next) {
        if (strcmp((*link)->name, name) == 0) {
            ax_memory_entry *entry = *link;
            *link = entry->next;
            ax_entry_free(entry);
            break;
        }
    }
    ax_unlock(&store->mutex);
    return 1;
}

static void ax_memory_destroy(void *context)
{
    ax_memory_store *store = (ax_memory_store *)context;
    while (store->entries) {
        ax_memory_entry *next = store->entries->next;
        ax_entry_free(store->entries);
        store->entries = next;
    }
    ax_mutex_destroy(&store->mutex);
    free(store);
}

authlyx_store *authlyx_memory_store_create(void)
{
    authlyx_store *store = (authlyx_store *)calloc(1, sizeof(authlyx_store));
    ax_memory_store *memory = (ax_memory_store *)calloc(1, sizeof(ax_memory_store));
    if (!store || !memory) {
        free(store);
        free(memory);
        return NULL;
    }
    ax_mutex_init(&memory->mutex);
    store->context = memory;
    store->load = ax_memory_load;
    store->save = ax_memory_save;
    store->remove = ax_memory_remove;
    store->destroy = ax_memory_destroy;
    return store;
}

static char *ax_file_path(const ax_file_store *store, const char *name)
{
    char hex[65];
#if defined(_WIN32)
    const char *separator = "\\";
#else
    const char *separator = "/";
#endif
    ax_sha256_hex(name, strlen(name), hex);
    return ax_concat(store->directory, separator, hex, ".dat", (const char *)NULL);
}

static int ax_file_load(void *context, const char *name, char **value, size_t *length)
{
    ax_file_store *store = (ax_file_store *)context;
    char *path = ax_file_path(store, name);
    char *data = NULL;
    size_t size = 0;
    int result;
    if (!path) {
        return -1;
    }
    result = ax_read_file(path, &data, &size);
    free(path);
    if (result != 1) {
        return result;
    }
    if (store->protect) {
        int ok = ax_protect(name, data, size, 0, value, length);
        free(data);
        return ok ? 1 : -1;
    }
    *value = data;
    *length = size;
    return 1;
}

static int ax_file_save(void *context, const char *name, const char *value, size_t length)
{
    ax_file_store *store = (ax_file_store *)context;
    char *path = ax_file_path(store, name);
    char *sealed = NULL;
    size_t sealed_length = 0;
    int ok;
    if (!path) {
        return 0;
    }
    if (store->protect && !ax_protect(name, value, length, 1, &sealed, &sealed_length)) {
        free(path);
        return 0;
    }
    ok = ax_make_directory(store->directory) &&
         ax_write_file(path, sealed ? sealed : value, sealed ? sealed_length : length);
    free(sealed);
    free(path);
    return ok;
}

static int ax_file_remove(void *context, const char *name)
{
    char *path = ax_file_path((ax_file_store *)context, name);
    int ok = path && ax_remove_file(path);
    free(path);
    return ok;
}

static void ax_file_destroy(void *context)
{
    ax_file_store *store = (ax_file_store *)context;
    free(store->directory);
    free(store);
}

static authlyx_store *ax_file_store_create(const char *directory, int protect)
{
    authlyx_store *store;
    ax_file_store *files;
    if (!directory || !*directory || !ax_make_directory(directory)) {
        return NULL;
    }
    store = (authlyx_store *)calloc(1, sizeof(authlyx_store));
    files = (ax_file_store *)calloc(1, sizeof(ax_file_store));
    if (!store || !files || !(files->directory = ax_strdup(directory))) {
        free(store);
        free(files);
        return NULL;
    }
    files->protect = protect;
    store->context = files;
    store->load = ax_file_load;
    store->save = ax_file_save;
    store->remove = ax_file_remove;
    store->destroy = ax_file_destroy;
    return store;
}

authlyx_store *authlyx_file_store_create(const char *directory)
{
    return ax_file_store_create(directory, 0);
}

authlyx_store *authlyx_protected_store_create(const char *directory)
{
#if defined(_WIN32)
    char *fallback = NULL;
    authlyx_store *store;
    if (!directory || !*directory) {
        fallback = ax_storage_directory();
        directory = fallback;
    }
    store = ax_file_store_create(directory, 1);
    free(fallback);
    return store;
#else
    (void)directory;
    return NULL;
#endif
}

void authlyx_store_destroy(authlyx_store *store)
{
    if (store) {
        if (store->destroy) {
            store->destroy(store->context);
        }
        free(store);
    }
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AX_OFFLINE_WINDOW 2592000000LL

typedef struct ax_outcome {
    int success;
    char *code;
    char *message;
    const char *kind;
    int status;
    char *request_id;
    authlyx_value *data;
} ax_outcome;

typedef struct ax_key_entry {
    char *id;
    unsigned char key[32];
} ax_key_entry;

typedef struct ax_keyset {
    ax_key_entry *entries;
    size_t count;
} ax_keyset;

struct authlyx_client {
    char *app_key;
    char *version;
    char *endpoint;
    char *system_id;
    char *build_hash;
    char *prefix;
    double budget;
    int retry_limit;
    int automatic;
    int update_prompt;
    ax_keyset response_keys;
    ax_keyset offline_keys;
    ax_keyset script_keys;
    authlyx_store *store;
    int owns_store;
    ax_http *http;
    ax_mutex lock;
    authlyx_connection_callback on_connection;
    authlyx_invalidated_callback on_invalidated;
    void *callback_context;
    const char *connection;
    unsigned char seed[32];
    unsigned char public_key[32];
    char *public_pem;
    char installation_hash[65];
    int64_t server_time;
    double anchor_monotonic;
    int64_t anchor_wall;
    authlyx_value *user;
    char *token;
    int64_t deadline;
    authlyx_value *offline;
    int offline_session;
    int update_offered;
    int logging_out;
    int closed;
    ax_thread heartbeat;
    int heartbeat_started;
    double heartbeat_due;
    int heartbeat_seconds;
    int jitter_seconds;
    authlyx_value *app_id;
    authlyx_value *identity_id;
    authlyx_value *session_id;
    char *slot;
    authlyx_value *credential;
};

static const authlyx_key ax_default_response_keys[] = {
    {"2318305346828e7b61e0447bfc4b3daac50dcda1b425814120ee3d6947609052",
     "-----BEGIN PUBLIC KEY-----\nMCowBQYDK2VwAyEAaXXIKXRn0uPJ16wc4SX1GLArAGTAPeVhreGxp4f9/6Q=\n-----END PUBLIC KEY-----\n"}};

static const authlyx_key ax_default_offline_keys[] = {
    {"d3ea94e9f098eece181306689713c9f4d984c0321948fbd0007ef471bcf5b7d2",
     "-----BEGIN PUBLIC KEY-----\nMCowBQYDK2VwAyEA7d2GrJ8SIUFor6bZuXo0NCX2k9SkHVz5PxOZDut3ydk=\n-----END PUBLIC KEY-----\n"}};

static const authlyx_key ax_default_script_keys[] = {
    {"5aec455eb0b10697",
     "-----BEGIN PUBLIC KEY-----\nMCowBQYDK2VwAyEA0zpUhvFdbX95R1Q0+105MZsJr0IJ/yFTNxSiUwqfFH0=\n-----END PUBLIC KEY-----\n"}};

static const char *const ax_invalidating[] = {
    "SESSION_EXPIRED", "ACCESS_REVOKED", "APP_PAUSED", "ACCESS_EXPIRED", "ACCESS_DENIED", "IP_BLACKLISTED",
    "IP_NOT_WHITELISTED", "SID_BLACKLISTED", "SID_NOT_WHITELISTED", "VERSION_NOT_ALLOWED", "HASH_NOT_ALLOWED",
    "COUNTRY_BLOCKED", "VPN_NOT_ALLOWED", "DEVICE_NOT_ALLOWED", "INVALID_CREDENTIALS", "APP_DISABLED", "IP_BLOCKED",
    "SID_BLOCKED", "UPDATE_REQUIRED", "VERSION_MISMATCH", "INVALID_HASH", "VPN_BLOCKED", "USER_BANNED",
    "USER_SUSPENDED", "USER_EXPIRED", "LICENSE_BANNED", "LICENSE_PAUSED", "LICENSE_EXPIRED", "MOTHERBOARD_BANNED",
    "MOTHERBOARD_PAUSED", "MOTHERBOARD_EXPIRED", "PROCESSOR_BANNED", "PROCESSOR_PAUSED", "PROCESSOR_EXPIRED"};

static void ax_outcome_init(ax_outcome *outcome)
{
    memset(outcome, 0, sizeof *outcome);
    outcome->kind = "";
}

static void ax_outcome_clear(ax_outcome *outcome)
{
    free(outcome->code);
    free(outcome->message);
    free(outcome->request_id);
    authlyx_value_free(outcome->data);
    ax_outcome_init(outcome);
}

static int ax_fail_full(ax_outcome *outcome, const char *code, const char *message, const char *kind, int status,
                        const char *request_id, authlyx_value *data)
{
    ax_outcome_clear(outcome);
    outcome->success = 0;
    outcome->code = ax_strdup(code ? code : "SERVER_ERROR");
    outcome->message = ax_strdup(message ? message : "The request failed.");
    outcome->kind = kind;
    outcome->status = status;
    outcome->request_id = ax_strdup(request_id ? request_id : "");
    outcome->data = data;
    return 0;
}

static int ax_fail(ax_outcome *outcome, const char *code, const char *message, const char *kind)
{
    return ax_fail_full(outcome, code, message, kind, 0, NULL, NULL);
}

static int ax_succeed(ax_outcome *outcome, const char *code, const char *message, authlyx_value *data)
{
    ax_outcome_clear(outcome);
    outcome->success = 1;
    outcome->code = ax_strdup(code);
    outcome->message = ax_strdup(message);
    outcome->request_id = ax_strdup("");
    outcome->data = data;
    return 1;
}

static int ax_finish(ax_outcome *outcome, authlyx_result *result)
{
    int success = outcome->success;
    if (result) {
        ax_outcome *stored = (ax_outcome *)malloc(sizeof(ax_outcome));
        memset(result, 0, sizeof *result);
        if (stored) {
            *stored = *outcome;
            if (!stored->code) {
                stored->code = ax_strdup(success ? "OK" : "OUT_OF_MEMORY");
            }
            if (!stored->message) {
                stored->message = ax_strdup("");
            }
            if (!stored->request_id) {
                stored->request_id = ax_strdup("");
            }
            result->success = success;
            result->code = stored->code ? stored->code : "";
            result->message = stored->message ? stored->message : "";
            result->kind = stored->kind ? stored->kind : "";
            result->status = stored->status;
            result->request_id = stored->request_id ? stored->request_id : "";
            result->data = stored->data;
            result->storage = stored;
            ax_outcome_init(outcome);
            return success;
        }
        result->success = 0;
        result->code = "OUT_OF_MEMORY";
        result->message = "Out of memory.";
        result->kind = "client";
        result->request_id = "";
    }
    ax_outcome_clear(outcome);
    return result ? 0 : success;
}

void authlyx_result_free(authlyx_result *result)
{
    ax_outcome *stored;
    if (!result) {
        return;
    }
    stored = (ax_outcome *)result->storage;
    if (stored) {
        ax_outcome_clear(stored);
        free(stored);
    }
    memset(result, 0, sizeof *result);
}

static void ax_keyset_free(ax_keyset *keys)
{
    size_t index;
    for (index = 0; index < keys->count; ++index) {
        free(keys->entries[index].id);
    }
    free(keys->entries);
    keys->entries = NULL;
    keys->count = 0;
}

static int ax_keyset_load(ax_keyset *keys, const authlyx_key *source, size_t count, int bind_id)
{
    size_t index;
    keys->entries = (ax_key_entry *)calloc(count ? count : 1, sizeof(ax_key_entry));
    keys->count = 0;
    if (!keys->entries) {
        return 0;
    }
    for (index = 0; index < count; ++index) {
        ax_key_entry *entry = &keys->entries[keys->count];
        char computed[65];
        if (!source[index].key_id || !source[index].public_key_pem ||
            !ax_public_key_from_pem(source[index].public_key_pem, entry->key)) {
            continue;
        }
        ax_key_id(entry->key, computed);
        if (bind_id && strcmp(computed, source[index].key_id) != 0) {
            continue;
        }
        entry->id = ax_strdup(source[index].key_id);
        if (!entry->id) {
            return 0;
        }
        keys->count++;
    }
    return 1;
}

static const unsigned char *ax_keyset_find(const ax_keyset *keys, const char *id)
{
    size_t index;
    if (!id) {
        return NULL;
    }
    for (index = 0; index < keys->count; ++index) {
        if (strcmp(keys->entries[index].id, id) == 0) {
            return keys->entries[index].key;
        }
    }
    return NULL;
}

static int64_t ax_now(const authlyx_client *client)
{
    if (!client->server_time) {
        return ax_wall();
    }
    return client->server_time + (int64_t)((ax_monotonic() - client->anchor_monotonic) * 1000);
}

static void ax_anchor(authlyx_client *client, int64_t server_time)
{
    client->server_time = server_time;
    client->anchor_monotonic = ax_monotonic();
    client->anchor_wall = ax_wall();
}

static void ax_state(authlyx_client *client, const char *state)
{
    if (strcmp(client->connection, state) == 0) {
        return;
    }
    client->connection = state;
    if (client->on_connection) {
        client->on_connection(client->callback_context, state);
    }
}

static char *ax_hash_of(const char *text)
{
    char hex[65];
    ax_sha256_hex(text, strlen(text), hex);
    return ax_strdup(hex);
}

static char *ax_slot_name(const authlyx_client *client, const char *slot)
{
    return ax_concat(client->prefix, ".offline.", slot, (const char *)NULL);
}

static char *ax_slots_name(const authlyx_client *client)
{
    return ax_concat(client->prefix, ".offline", (const char *)NULL);
}

static authlyx_value *ax_store_load_json(authlyx_client *client, const char *name)
{
    char *value = NULL;
    size_t length = 0;
    authlyx_value *parsed;
    if (client->store->load(client->store->context, name, &value, &length) != 1 || !value) {
        free(value);
        return NULL;
    }
    parsed = ax_parse(value, length);
    ax_wipe(value, length);
    free(value);
    return parsed;
}

static int ax_store_save_json(authlyx_client *client, const char *name, const authlyx_value *value)
{
    size_t length = 0;
    char *text = ax_encode(value, &length);
    int ok = text && client->store->save(client->store->context, name, text, length);
    if (text) {
        ax_wipe(text, length);
        free(text);
    }
    return ok;
}

static authlyx_value *ax_vault_slots(authlyx_client *client)
{
    char *name = ax_slots_name(client);
    authlyx_value *saved = name ? ax_store_load_json(client, name) : NULL;
    const authlyx_value *list = ax_get(saved, "slots");
    authlyx_value *slots = ax_array();
    size_t index;
    free(name);
    for (index = 0; slots && list && list->type == AUTHLYX_ARRAY && index < list->count; ++index) {
        const authlyx_value *item = list->members[index].value;
        if (item->type == AUTHLYX_STRING) {
            ax_push(slots, ax_string(item->string));
        }
    }
    authlyx_value_free(saved);
    return slots;
}

static void ax_vault_save_slots(authlyx_client *client, authlyx_value *slots)
{
    char *name = ax_slots_name(client);
    if (!name) {
        return;
    }
    if (!slots || slots->count == 0) {
        client->store->remove(client->store->context, name);
    } else {
        authlyx_value *wrapper = ax_object();
        if (wrapper && ax_set(wrapper, "slots", authlyx_value_copy(slots))) {
            ax_store_save_json(client, name, wrapper);
        }
        authlyx_value_free(wrapper);
    }
    free(name);
}

static authlyx_value *ax_vault_load(authlyx_client *client, const char *slot)
{
    char *name = ax_slot_name(client, slot);
    authlyx_value *record = name ? ax_store_load_json(client, name) : NULL;
    free(name);
    if (record && record->type != AUTHLYX_OBJECT) {
        authlyx_value_free(record);
        record = NULL;
    }
    return record;
}

static int ax_vault_persist(authlyx_client *client, const char *slot, const authlyx_value *record)
{
    char *name = ax_slot_name(client, slot);
    int ok = name && ax_store_save_json(client, name, record);
    free(name);
    return ok;
}

static int ax_vault_save(authlyx_client *client, const char *slot, const authlyx_value *record)
{
    authlyx_value *slots;
    size_t index;
    int found = 0;
    if (!ax_vault_persist(client, slot, record)) {
        return 0;
    }
    slots = ax_vault_slots(client);
    if (!slots) {
        return 0;
    }
    for (index = 0; index < slots->count; ++index) {
        if (ax_equal(slots->members[index].value->string, slot)) {
            found = 1;
        }
    }
    if (!found) {
        ax_push(slots, ax_string(slot));
    }
    ax_vault_save_slots(client, slots);
    authlyx_value_free(slots);
    return 1;
}

static void ax_vault_forget(authlyx_client *client, const char *slot)
{
    char *name;
    authlyx_value *slots, *kept;
    size_t index;
    if (!slot || !*slot) {
        return;
    }
    name = ax_slot_name(client, slot);
    if (name) {
        client->store->remove(client->store->context, name);
        free(name);
    }
    slots = ax_vault_slots(client);
    kept = ax_array();
    for (index = 0; slots && kept && index < slots->count; ++index) {
        if (!ax_equal(slots->members[index].value->string, slot)) {
            ax_push(kept, ax_string(slots->members[index].value->string));
        }
    }
    ax_vault_save_slots(client, kept);
    authlyx_value_free(slots);
    authlyx_value_free(kept);
}

static int64_t ax_record_now(const authlyx_client *client, const authlyx_value *record)
{
    int64_t trusted = 0, local = 0;
    if (client->server_time) {
        return ax_now(client);
    }
    ax_get_integer(record, "trustedTime", &trusted);
    ax_get_integer(record, "localTime", &local);
    return trusted + ax_wall() - local;
}

static int ax_vault_valid(const authlyx_client *client, const authlyx_value *record)
{
    const authlyx_value *permit;
    const char *payload, *signature, *key_id;
    const unsigned char *key;
    authlyx_value *claims;
    int64_t local, issued, expires, trusted = 0, now, wall = ax_wall();
    int valid;
    if (!record || record->type != AUTHLYX_OBJECT || wall < client->anchor_wall ||
        !ax_get_integer(record, "localTime", &local) || wall < local) {
        return 0;
    }
    permit = ax_get(record, "permit");
    payload = ax_get_string(permit, "signedPayload");
    signature = ax_get_string(permit, "signature");
    if (!payload || !signature || strlen(payload) > 4096) {
        return 0;
    }
    claims = ax_parse(payload, strlen(payload));
    key_id = ax_get_string(claims, "keyId");
    key = ax_keyset_find(&client->offline_keys, key_id);
    if (!key || !ax_verify_base64(signature, payload, strlen(payload), key) || !ax_get_integer(claims, "issuedAt", &issued) ||
        !ax_get_integer(claims, "expiresAt", &expires)) {
        authlyx_value_free(claims);
        return 0;
    }
    ax_get_integer(record, "trustedTime", &trusted);
    now = ax_record_now(client, record);
    valid = ax_equal(ax_get_string(claims, "type"), "authlyx.offline.v1") &&
            ax_json_equal(ax_get(claims, "appId"), ax_get(record, "appId")) &&
            ax_json_equal(ax_get(claims, "subjectId"), ax_get(record, "identityId")) &&
            ax_equal(ax_get_string(claims, "installationKeyHash"), client->installation_hash) && issued <= now &&
            now < expires && expires - issued > 0 && expires - issued <= AX_OFFLINE_WINDOW && now >= trusted;
    authlyx_value_free(claims);
    return valid;
}

static char *ax_offline_slot(const char *kind, const char *username, const char *license_key)
{
    ax_buffer buffer;
    const char *value = "";
    char *trimmed = NULL;
    char *hashed;
    char *text;
    size_t start = 0, end;
    if (strcmp(kind, "user") == 0) {
        value = username;
    } else if (strcmp(kind, "license") == 0) {
        value = license_key;
    }
    end = strlen(value);
    while (start < end && (value[start] == ' ' || (value[start] >= '\t' && value[start] <= '\r'))) {
        start++;
    }
    while (end > start && (value[end - 1] == ' ' || (value[end - 1] >= '\t' && value[end - 1] <= '\r'))) {
        end--;
    }
    trimmed = ax_strndup(value + start, end - start);
    if (!trimmed) {
        return NULL;
    }
    if (strcmp(kind, "user") == 0) {
        char *cursor;
        for (cursor = trimmed; *cursor; ++cursor) {
            if (*cursor >= 'A' && *cursor <= 'Z') {
                *cursor = (char)(*cursor - 'A' + 'a');
            }
        }
    }
    ax_buffer_init(&buffer);
    ax_buffer_text(&buffer, kind);
    ax_buffer_char(&buffer, '\n');
    ax_buffer_text(&buffer, trimmed);
    ax_wipe_free(trimmed);
    text = ax_buffer_finish(&buffer, NULL);
    hashed = text ? ax_hash_of(text) : NULL;
    ax_wipe_free(text);
    return hashed;
}

static char *ax_verifier(const char *secret, const unsigned char *salt, size_t salt_length)
{
    unsigned char derived[32];
    char *encoded;
    ax_pbkdf2_sha256((const unsigned char *)secret, strlen(secret), salt, salt_length, 120000, derived, sizeof derived);
    encoded = ax_base64(derived, sizeof derived);
    ax_wipe(derived, sizeof derived);
    return encoded;
}

static int ax_record_ok(const authlyx_client *client, const authlyx_value *record)
{
    return !client->closed && !client->logging_out && ax_vault_valid(client, record);
}

static void ax_set_integer(authlyx_value *object, const char *key, int64_t value)
{
    ax_set(object, key, ax_number((double)value));
}

static void ax_persist_offline(authlyx_client *client)
{
    authlyx_value *updated = authlyx_value_copy(client->offline);
    if (!updated) {
        return;
    }
    ax_set_integer(updated, "trustedTime", ax_record_now(client, client->offline));
    ax_set_integer(updated, "localTime", ax_wall());
    authlyx_value_free(client->offline);
    client->offline = updated;
    ax_vault_persist(client, client->slot, updated);
}

static int ax_offline_ready(authlyx_client *client)
{
    if (!client->offline_session || !ax_record_ok(client, client->offline)) {
        return 0;
    }
    ax_persist_offline(client);
    return 1;
}

static void ax_clear_offline(authlyx_client *client)
{
    authlyx_value_free(client->offline);
    client->offline = NULL;
    client->offline_session = 0;
    ax_vault_forget(client, client->slot);
}

static void ax_reset_user(authlyx_client *client)
{
    authlyx_value_free(client->user);
    client->user = ax_object();
}

static void ax_clear_token(authlyx_client *client)
{
    if (client->token) {
        ax_wipe_free(client->token);
        client->token = NULL;
    }
    client->deadline = 0;
}

static void ax_schedule_heartbeat(authlyx_client *client, int start)
{
    if (start && client->automatic && !client->closed && client->token) {
        double jitter = 0;
        unsigned char random[2];
        if (client->jitter_seconds && ax_random(random, sizeof random)) {
            jitter = (((double)(random[0] | (random[1] << 8)) / 65535.0) * 2 - 1) * client->jitter_seconds;
        }
        client->heartbeat_due = ax_monotonic() + (client->heartbeat_seconds + jitter < 1 ? 1 : client->heartbeat_seconds + jitter);
    } else {
        client->heartbeat_due = 0;
    }
    ax_signal(&client->lock);
}

static void ax_invalidate(authlyx_client *client, const ax_outcome *reason)
{
    ax_clear_token(client);
    ax_reset_user(client);
    ax_schedule_heartbeat(client, 0);
    ax_clear_offline(client);
    if (client->on_invalidated) {
        authlyx_result view;
        memset(&view, 0, sizeof view);
        view.success = 0;
        view.code = reason->code ? reason->code : "";
        view.message = reason->message ? reason->message : "";
        view.kind = reason->kind ? reason->kind : "";
        view.status = reason->status;
        view.request_id = reason->request_id ? reason->request_id : "";
        view.data = reason->data;
        client->on_invalidated(client->callback_context, &view);
    }
}

static authlyx_value *ax_verify_response(authlyx_client *client, const authlyx_value *outer, long status,
                                         const char *path, const char *body_hash, const char *nonce)
{
    const authlyx_value *proof = ax_get(outer, "verification");
    const char *key_id = ax_get_string(proof, "keyId");
    const char *payload = ax_get_string(proof, "signedPayload");
    const char *signature = ax_get_string(proof, "signature");
    const unsigned char *key = ax_keyset_find(&client->response_keys, key_id);
    authlyx_value *signed_value, *envelope, *expected, *response = NULL;
    const authlyx_value *http_status;
    int64_t server_time = 0;
    int valid;
    if (!key || !payload || !signature || strlen(payload) > AX_RESPONSE_LIMIT ||
        !ax_verify_base64(signature, payload, strlen(payload), key)) {
        return NULL;
    }
    signed_value = ax_parse(payload, strlen(payload));
    envelope = authlyx_value_copy(outer);
    expected = ax_object();
    if (!signed_value || !envelope || !expected) {
        authlyx_value_free(signed_value);
        authlyx_value_free(envelope);
        authlyx_value_free(expected);
        return NULL;
    }
    ax_remove(envelope, "verification");
    ax_set(expected, "method", ax_string("POST"));
    ax_set(expected, "path", ax_string(path));
    ax_set(expected, "nonce", ax_string(nonce));
    ax_set(expected, "bodySha256", ax_string(body_hash));
    http_status = ax_get(signed_value, "httpStatus");
    valid = signed_value->type == AUTHLYX_OBJECT && ax_equal(ax_get_string(signed_value, "type"), "authlyx.response.v3") &&
            ax_equal(ax_get_string(signed_value, "keyId"), key_id) && http_status && http_status->type == AUTHLYX_NUMBER &&
            http_status->number == (double)status && ax_json_equal(ax_get(signed_value, "request"), expected) &&
            ax_json_equal(ax_get(signed_value, "response"), envelope) && ax_get_string(envelope, "message") &&
            ax_get(envelope, "success") && ax_get(envelope, "success")->type == AUTHLYX_BOOL &&
            ax_get_string(envelope, "code") && ax_get_string(envelope, "requestId") &&
            ax_parse_time(ax_get_string(signed_value, "serverTime"), &server_time);
    if (valid) {
        ax_anchor(client, server_time);
        response = authlyx_value_copy(ax_get(signed_value, "response"));
    }
    authlyx_value_free(signed_value);
    authlyx_value_free(envelope);
    authlyx_value_free(expected);
    return response;
}

static double ax_retry_delay(const authlyx_client *client, const char *after, int attempt)
{
    const char *cursor;
    int64_t when;
    if (!after || !*after) {
        return 0.15 * (attempt + 1);
    }
    for (cursor = after; *cursor >= '0' && *cursor <= '9'; ++cursor) {
    }
    if (!*cursor) {
        return atof(after);
    }
    when = ax_http_date(after);
    return when < 0 ? client->budget : (double)(when - ax_wall()) / 1000.0;
}

static int ax_send(authlyx_client *client, const char *path, const char *body, size_t body_length, int auth,
                   int retry, ax_outcome *outcome)
{
    double started = ax_monotonic();
    int attempt = 0;
    char body_hash[65], token_hash[65];
    ax_sha256_hex(body, body_length, body_hash);
    if (auth) {
        ax_sha256_hex(client->token, strlen(client->token), token_hash);
    }
    for (;;) {
        double remaining = client->budget - (ax_monotonic() - started);
        unsigned char nonce_bytes[24];
        char nonce[49], timestamp[32], nonce_header[80], timestamp_header[64];
        char *authorization = NULL, *signature_header = NULL;
        const char *headers[5];
        size_t header_count = 0;
        ax_reply reply;
        authlyx_value *outer, *verified;
        const authlyx_value *success_value;
        const char *kind;
        int sent, succeeded;
        if (remaining <= 0) {
            return ax_fail(outcome, "NETWORK_TIMEOUT", "The request timed out. Try again when connected.", "network");
        }
        if (!ax_random(nonce_bytes, sizeof nonce_bytes)) {
            return ax_fail(outcome, "RANDOM_UNAVAILABLE", "The OS random source is unavailable.", "security");
        }
        ax_hex(nonce_bytes, sizeof nonce_bytes, nonce);
        snprintf(timestamp, sizeof timestamp, "%lld", (long long)ax_now(client));
        snprintf(nonce_header, sizeof nonce_header, "X-AuthlyX-Nonce: %s", nonce);
        headers[header_count++] = "Content-Type: application/json";
        headers[header_count++] = nonce_header;
        if (auth) {
            authlyx_value *proof = ax_object();
            unsigned char raw[64];
            char *encoded_proof, *signature;
            size_t proof_length = 0;
            ax_set(proof, "type", ax_string("authlyx.request.v3"));
            ax_set(proof, "method", ax_string("POST"));
            ax_set(proof, "path", ax_string(path));
            ax_set(proof, "bodySha256", ax_string(body_hash));
            ax_set(proof, "nonce", ax_string(nonce));
            ax_set(proof, "timestamp", ax_string(timestamp));
            ax_set(proof, "tokenHash", ax_string(token_hash));
            encoded_proof = ax_encode(proof, &proof_length);
            authlyx_value_free(proof);
            if (!encoded_proof) {
                return ax_fail(outcome, "OUT_OF_MEMORY", "Out of memory.", "client");
            }
            ax_ed25519_sign(raw, (const unsigned char *)encoded_proof, proof_length, client->seed, client->public_key);
            free(encoded_proof);
            signature = ax_base64(raw, sizeof raw);
            authorization = ax_concat("Authorization: Bearer ", client->token, (const char *)NULL);
            signature_header = signature ? ax_concat("X-AuthlyX-Signature: ", signature, (const char *)NULL) : NULL;
            free(signature);
            if (!authorization || !signature_header) {
                ax_wipe_free(authorization);
                free(signature_header);
                return ax_fail(outcome, "OUT_OF_MEMORY", "Out of memory.", "client");
            }
            snprintf(timestamp_header, sizeof timestamp_header, "X-AuthlyX-Timestamp: %s", timestamp);
            headers[header_count++] = authorization;
            headers[header_count++] = timestamp_header;
            headers[header_count++] = signature_header;
        }
        memset(&reply, 0, sizeof reply);
        {
            char *url = ax_concat(client->endpoint, path, (const char *)NULL);
            sent = url ? ax_http_post(client->http, url, headers, header_count, body, body_length, remaining, &reply)
                       : AX_HTTP_FAILED;
            free(url);
        }
        ax_wipe_free(authorization);
        free(signature_header);
        if (sent != AX_HTTP_OK) {
            ax_state(client, "disconnected");
            if (sent == AX_HTTP_TIMEOUT) {
                return ax_fail(outcome, "NETWORK_TIMEOUT", "The request timed out. Try again when connected.", "network");
            }
            if (retry && attempt < client->retry_limit && ax_monotonic() - started + 0.2 < client->budget) {
                ax_sleep(0.15);
                attempt++;
                continue;
            }
            return ax_fail(outcome, "NETWORK_ERROR", "Could not connect to AuthlyX.", "network");
        }
        if (reply.too_large) {
            ax_reply_release(&reply);
            return ax_fail(outcome, "RESPONSE_INVALID", "The server response is too large.", "security");
        }
        outer = ax_parse(reply.body, reply.length);
        if (!outer || outer->type != AUTHLYX_OBJECT) {
            long status = reply.status;
            authlyx_value_free(outer);
            ax_reply_release(&reply);
            if (status >= 500) {
                return ax_fail_full(outcome, "SERVICE_UNAVAILABLE", "The service is temporarily unavailable.", "network",
                                    (int)status, NULL, NULL);
            }
            return ax_fail_full(outcome, "RESPONSE_INVALID", "The server response is not valid JSON.", "security",
                                (int)status, NULL, NULL);
        }
        if (!ax_get(outer, "verification") && reply.status >= 500) {
            long status = reply.status;
            authlyx_value_free(outer);
            ax_reply_release(&reply);
            return ax_fail_full(outcome, "SERVICE_UNAVAILABLE", "The service is temporarily unavailable.", "network",
                                (int)status, NULL, NULL);
        }
        verified = ax_verify_response(client, outer, reply.status, path, body_hash, nonce);
        authlyx_value_free(outer);
        if (!verified) {
            ax_reply_release(&reply);
            return ax_fail(outcome, "RESPONSE_INVALID", "The server response could not be verified.", "security");
        }
        ax_state(client, "online");
        success_value = ax_get(verified, "success");
        succeeded = success_value && success_value->boolean && reply.status < 400;
        if (succeeded) {
            authlyx_value *data = authlyx_value_copy(ax_get(verified, "data"));
            ax_outcome_clear(outcome);
            outcome->success = 1;
            outcome->code = ax_strdup(ax_get_string(verified, "code"));
            outcome->message = ax_strdup(ax_get_string(verified, "message"));
            outcome->request_id = ax_strdup(ax_get_string(verified, "requestId"));
            outcome->status = (int)reply.status;
            outcome->data = data ? data : ax_null();
            authlyx_value_free(verified);
            ax_reply_release(&reply);
            return 1;
        }
        kind = reply.status == 429 || reply.status >= 500 ? "network" : "server";
        if (retry && attempt < client->retry_limit &&
            (strcmp(kind, "network") == 0 || ax_equal(ax_get_string(verified, "code"), "REQUEST_TIME_INVALID"))) {
            double delay = ax_retry_delay(client, reply.retry_after, attempt);
            if (delay >= 0 && delay < client->budget - (ax_monotonic() - started) - 0.05) {
                authlyx_value_free(verified);
                ax_reply_release(&reply);
                ax_sleep(delay);
                attempt++;
                continue;
            }
        }
        ax_fail_full(outcome, ax_get_string(verified, "code"), ax_get_string(verified, "message"), kind, (int)reply.status,
                     ax_get_string(verified, "requestId"), authlyx_value_copy(ax_get(verified, "data")));
        authlyx_value_free(verified);
        ax_reply_release(&reply);
        return 0;
    }
}

static int ax_is_invalidating(const char *code)
{
    size_t index;
    for (index = 0; code && index < sizeof ax_invalidating / sizeof ax_invalidating[0]; ++index) {
        if (strcmp(code, ax_invalidating[index]) == 0) {
            return 1;
        }
    }
    return 0;
}

static int ax_request(authlyx_client *client, const char *path, authlyx_value *data, int auth, int retry,
                      ax_outcome *outcome)
{
    char *body;
    size_t length = 0;
    int ok;
    if (client->closed) {
        authlyx_value_free(data);
        return ax_fail(outcome, "DISPOSED", "This client is closed.", "cancelled");
    }
    if (auth && !client->token) {
        authlyx_value_free(data);
        return ax_fail(outcome, "NOT_SIGNED_IN", "Sign in before using this feature.", "server");
    }
    body = data ? ax_encode(data, &length) : NULL;
    authlyx_value_free(data);
    if (!body) {
        return ax_fail(outcome, "INVALID_ARGUMENT", "Text sent to AuthlyX must be valid UTF-8.", "client");
    }
    ok = ax_send(client, path, body, length, auth, retry, outcome);
    ax_wipe(body, length);
    free(body);
    if (ok) {
        return 1;
    }
    if (strcmp(outcome->kind, "security") == 0) {
        ax_state(client, "untrusted");
        ax_invalidate(client, outcome);
    } else if (strcmp(outcome->kind, "network") == 0) {
        ax_state(client, "disconnected");
    } else if (auth && ax_is_invalidating(outcome->code)) {
        ax_invalidate(client, outcome);
    }
    return 0;
}

static int ax_lease(authlyx_client *client, const authlyx_value *data, ax_outcome *outcome)
{
    int64_t deadline = 0, heartbeat = 600, jitter = 15;
    static const char *const copied[] = {"features", "featureValues", "metadata"};
    size_t index;
    if (!ax_parse_time(ax_get_string(data, "accessDeadline"), &deadline) || deadline <= 0 ||
        deadline > ax_now(client) + 7200100) {
        ax_fail(outcome, "LEASE_INVALID", "The session deadline is invalid.", "security");
        ax_invalidate(client, outcome);
        return 0;
    }
    client->deadline = deadline;
    for (index = 0; index < sizeof copied / sizeof copied[0]; ++index) {
        const authlyx_value *value = ax_get(data, copied[index]);
        if (value) {
            ax_set(client->user, copied[index], authlyx_value_copy(value));
        }
    }
    if (ax_get(data, "heartbeatSeconds")) {
        const authlyx_value *value = ax_get(data, "heartbeatSeconds");
        heartbeat = value->type == AUTHLYX_NUMBER ? (int64_t)value->number : 600;
    }
    if (ax_get(data, "jitterSeconds")) {
        const authlyx_value *value = ax_get(data, "jitterSeconds");
        jitter = value->type == AUTHLYX_NUMBER ? (int64_t)value->number : 15;
    }
    client->heartbeat_seconds = (int)(heartbeat < 1 ? 1 : heartbeat > 3600 ? 3600 : heartbeat);
    client->jitter_seconds = (int)(jitter < 0 ? 0 : jitter > 15 ? 15 : jitter);
    return 1;
}

static int ax_session_check(authlyx_client *client, ax_outcome *outcome)
{
    if (!ax_request(client, "/v3/session/check", ax_object(), 1, 1, outcome)) {
        return 0;
    }
    if (!ax_lease(client, outcome->data, outcome)) {
        return 0;
    }
    ax_schedule_heartbeat(client, 1);
    return 1;
}

static int ax_protected(authlyx_client *client, const char *path, authlyx_value *data, int retry, ax_outcome *outcome)
{
    if (client->token && client->deadline <= ax_now(client) && !ax_session_check(client, outcome)) {
        authlyx_value_free(data);
        return 0;
    }
    return ax_request(client, path, data, 1, retry, outcome);
}

static void ax_offer_update(authlyx_client *client, const authlyx_value *data, const char *code, const char *message,
                            int wait)
{
    const authlyx_value *update = ax_get(data, "update");
    const char *url, *latest, *notes, *title;
    int required;
    ax_buffer body;
    char *text;
    if (!client->update_prompt || !update || update->type != AUTHLYX_OBJECT) {
        return;
    }
    url = ax_get_string(update, "url");
    if (!url || (strncmp(url, "https://", 8) != 0 && strncmp(url, "http://", 7) != 0)) {
        url = "";
    }
    required = ax_equal(code, "UPDATE_REQUIRED") || ax_equal(code, "VERSION_MISMATCH");
    if (!required) {
        const authlyx_value *available = ax_get(data, "updateAvailable");
        if (client->update_offered || !available || available->type != AUTHLYX_BOOL || !available->boolean || !*url) {
            return;
        }
        client->update_offered = 1;
    }
    latest = ax_get_string(update, "version");
    notes = ax_get_string(update, "notes");
    ax_buffer_init(&body);
    if (required) {
        ax_buffer_text(&body, message);
    } else {
        ax_buffer_text(&body, "Version ");
        ax_buffer_text(&body, latest ? latest : "");
        ax_buffer_text(&body, " is available.");
    }
    ax_buffer_text(&body, "\n\nYour version: ");
    ax_buffer_text(&body, client->version);
    if (latest && *latest) {
        ax_buffer_text(&body, "\nLatest version: ");
        ax_buffer_text(&body, latest);
    }
    if (notes && *notes) {
        ax_buffer_text(&body, "\n\n");
        ax_buffer_text(&body, notes);
    }
    if (*url) {
        ax_buffer_text(&body, "\n\nOpen the download page?");
    }
    text = ax_buffer_finish(&body, NULL);
    title = ax_equal(code, "UPDATE_REQUIRED") ? "Update required"
            : ax_equal(code, "VERSION_MISMATCH") ? "Version not supported"
                                                  : "Update available";
    if (text) {
        ax_show_update(title, text, url, wait);
        free(text);
    }
}

static int ax_initialize(authlyx_client *client, ax_outcome *outcome)
{
    authlyx_value *data = ax_object();
    ax_set(data, "appKey", ax_string(client->app_key));
    ax_set(data, "version", ax_string(client->version));
    if (ax_request(client, "/v3/initialize", data, 0, 1, outcome)) {
        return 1;
    }
    if (strcmp(outcome->kind, "network") == 0) {
        if (authlyx_has_offline_access(client)) {
            return ax_succeed(outcome, "OFFLINE_MODE", "You are offline. Sign in with the account you saved offline access for.",
                              ax_object());
        }
        free(outcome->message);
        outcome->message = ax_strdup("Could not connect to AuthlyX. Check your internet connection.");
        return 0;
    }
    if (strcmp(outcome->kind, "server") == 0) {
        ax_offer_update(client, outcome->data, outcome->code, outcome->message, 1);
    }
    return 0;
}

static int ax_offline_sign_in(authlyx_client *client, const char *kind, const char *username, const char *password,
                              const char *license_key, ax_outcome *outcome)
{
    char *slot = ax_offline_slot(kind, username, license_key);
    authlyx_value *record = slot ? ax_vault_load(client, slot) : NULL;
    authlyx_value *data;
    const authlyx_value *user_data;
    if (!record || !ax_record_ok(client, record)) {
        if (record) {
            ax_vault_forget(client, slot);
        }
        authlyx_value_free(record);
        free(slot);
        return ax_fail(outcome, "OFFLINE_UNAVAILABLE",
                       "Could not connect to AuthlyX, and this PC has no saved offline access for that account. Check your "
                       "internet connection and try again.",
                       "network");
    }
    if (strcmp(kind, "device") != 0) {
        size_t salt_length = 0;
        unsigned char *salt = ax_unbase64(ax_get_string(record, "salt"), &salt_length);
        char *actual = salt ? ax_verifier(strcmp(kind, "user") == 0 ? password : license_key, salt, salt_length) : NULL;
        int matches = actual && ax_constant_equal(actual, ax_get_string(record, "verifier"));
        free(salt);
        ax_wipe_free(actual);
        if (!matches) {
            authlyx_value_free(record);
            free(slot);
            if (strcmp(kind, "user") == 0) {
                return ax_fail(outcome, "INVALID_CREDENTIALS", "Username or password is incorrect.", "server");
            }
            return ax_fail(outcome, "LICENSE_NOT_FOUND", "License not found.", "server");
        }
    }
    if (!client->server_time) {
        ax_anchor(client, ax_record_now(client, record));
    }
    authlyx_value_free(client->app_id);
    authlyx_value_free(client->identity_id);
    client->app_id = authlyx_value_copy(ax_get(record, "appId"));
    client->identity_id = authlyx_value_copy(ax_get(record, "identityId"));
    free(client->slot);
    client->slot = slot;
    user_data = ax_get(record, "userData");
    authlyx_value_free(client->user);
    client->user = user_data && user_data->type == AUTHLYX_OBJECT ? authlyx_value_copy(user_data) : ax_object();
    authlyx_value_free(client->offline);
    client->offline = record;
    client->offline_session = 1;
    ax_persist_offline(client);
    data = ax_object();
    ax_set(data, "offline", ax_bool(1));
    ax_set(data, "identity", authlyx_value_copy(client->user));
    return ax_succeed(outcome, "OFFLINE_ACCESS",
                      "Signed in with saved offline access. Online features are unavailable until you reconnect.", data);
}

static authlyx_value *ax_text_or_null(const authlyx_value *value)
{
    return value ? authlyx_value_copy(value) : ax_null();
}

static void ax_build_user(authlyx_client *client, const authlyx_value *identity)
{
    const char *type = ax_get_string(identity, "type");
    const char *name = ax_get_string(identity, "name");
    const char *license = ax_get_string(identity, "licenseKey");
    authlyx_value *user = identity && identity->type == AUTHLYX_OBJECT ? authlyx_value_copy(identity) : ax_object();
    if (!user) {
        return;
    }
    if (!license || !*license) {
        license = ax_equal(type, "license") && name ? name : "";
    }
    ax_set(user, "Username", ax_string(ax_equal(type, "user") && name ? name : ""));
    ax_set(user, "LicenseKey", ax_string(license));
    ax_set(user, "SID", ax_text_or_null(ax_get(identity, "systemId")));
    ax_set(user, "Email", ax_text_or_null(ax_get(identity, "email")));
    ax_set(user, "Plan", ax_text_or_null(ax_get(identity, "plan")));
    ax_set(user, "ExpiryDate", ax_text_or_null(ax_get(identity, "expiry")));
    ax_set(user, "Country", ax_text_or_null(ax_get(identity, "country")));
    ax_set(user, "IpAddress", ax_text_or_null(ax_get(identity, "ipAddress")));
    ax_set(user, "DeviceLimit", ax_text_or_null(ax_get(identity, "deviceLimit")));
    authlyx_value_free(client->user);
    client->user = user;
}

static int ax_sign_in(authlyx_client *client, const char *kind, const char *username, const char *password,
                      const char *license_key, ax_outcome *outcome)
{
    authlyx_value *request, *operation, *proof, *payload_value, *public_data;
    const authlyx_value *challenge, *data, *identity;
    const char *payload, *challenge_id, *token, *stored_kind;
    char *encoded, *signature, *salt_text;
    unsigned char raw[64], salt[16];
    size_t length = 0;
    if (client->token || client->offline_session) {
        return ax_fail(outcome, "ALREADY_SIGNED_IN", "Sign out before starting another session.", "server");
    }
    client->logging_out = 0;
    request = ax_object();
    ax_set(request, "appKey", ax_string(client->app_key));
    ax_set(request, "installationPublicKey", ax_string(client->public_pem));
    if (!ax_request(client, "/v3/challenge", request, 0, 0, outcome)) {
        if (strcmp(outcome->kind, "network") != 0 || strcmp(kind, "register") == 0) {
            return 0;
        }
        return ax_offline_sign_in(client, kind, username, password, license_key, outcome);
    }
    challenge = outcome->data;
    payload = ax_get_string(challenge, "payload");
    challenge_id = ax_get_string(challenge, "challengeId");
    if (!payload || !challenge_id) {
        return ax_fail(outcome, "RESPONSE_INVALID", "The sign-in challenge is invalid.", "security");
    }
    operation = ax_object();
    ax_set(operation, "type", ax_string(kind));
    ax_set(operation, "appKey", ax_string(client->app_key));
    ax_set(operation, "version", ax_string(client->version));
    ax_set(operation, "sid", ax_string(client->system_id));
    ax_set(operation, "hash", ax_string(client->build_hash));
    ax_set(operation, "username", ax_string(username));
    ax_set(operation, "password", ax_string(password));
    ax_set(operation, "licenseKey", ax_string(license_key));
    ax_set(operation, "device", ax_device());
    proof = ax_object();
    ax_set(proof, "challenge", ax_string(payload));
    ax_set(proof, "operation", authlyx_value_copy(operation));
    encoded = ax_encode(proof, &length);
    authlyx_value_free(proof);
    if (!encoded) {
        authlyx_value_free(operation);
        return ax_fail(outcome, "INVALID_ARGUMENT", "Text sent to AuthlyX must be valid UTF-8.", "client");
    }
    ax_ed25519_sign(raw, (const unsigned char *)encoded, length, client->seed, client->public_key);
    ax_wipe(encoded, length);
    free(encoded);
    signature = ax_base64(raw, sizeof raw);
    payload_value = ax_parse(payload, strlen(payload));
    authlyx_value_free(client->app_id);
    client->app_id = authlyx_value_copy(ax_get(payload_value, "appId"));
    authlyx_value_free(payload_value);
    ax_set(operation, "challengeId", ax_string(challenge_id));
    ax_set(operation, "signature", ax_string(signature));
    free(signature);
    if (!ax_request(client, "/v3/login", operation, 0, 0, outcome)) {
        return 0;
    }
    data = outcome->data;
    identity = ax_get(data, "identity");
    token = ax_get_string(data, "token");
    if (!token) {
        return ax_fail(outcome, "RESPONSE_INVALID", "The sign-in response is invalid.", "security");
    }
    ax_build_user(client, identity);
    authlyx_value_free(client->identity_id);
    authlyx_value_free(client->session_id);
    client->identity_id = authlyx_value_copy(ax_get(data, "identityId"));
    client->session_id = authlyx_value_copy(ax_get(data, "sessionId"));
    client->token = ax_strdup(token);
    stored_kind = strcmp(kind, "register") == 0 ? "user" : kind;
    free(client->slot);
    client->slot = ax_offline_slot(stored_kind, username, license_key);
    authlyx_value_free(client->credential);
    client->credential = ax_object();
    if (!ax_random(salt, sizeof salt)) {
        return ax_fail(outcome, "RANDOM_UNAVAILABLE", "The OS random source is unavailable.", "security");
    }
    salt_text = ax_base64(salt, sizeof salt);
    ax_set(client->credential, "kind", ax_string(stored_kind));
    ax_set(client->credential, "salt", ax_string(salt_text));
    free(salt_text);
    if (strcmp(stored_kind, "device") == 0) {
        ax_set(client->credential, "verifier", ax_string(""));
    } else {
        char *verifier = ax_verifier(strcmp(stored_kind, "user") == 0 ? password : license_key, salt, sizeof salt);
        ax_set(client->credential, "verifier", ax_string(verifier));
        ax_wipe_free(verifier);
    }
    if (!ax_lease(client, data, outcome)) {
        return 0;
    }
    public_data = authlyx_value_copy(data);
    ax_remove(public_data, "token");
    authlyx_value_free(outcome->data);
    outcome->data = public_data;
    ax_schedule_heartbeat(client, 1);
    ax_offer_update(client, public_data, outcome->code, outcome->message, 0);
    return 1;
}

static int ax_valid_script(authlyx_client *client, const authlyx_value *data, const char *name, long revision)
{
    const char *payload = ax_get_string(data, "signedPayload");
    const char *signature = ax_get_string(data, "signature");
    const authlyx_value *content = ax_get(data, "content");
    const unsigned char *key;
    authlyx_value *manifest;
    int64_t issued, expires, minimum, current, bytes, now = ax_now(client);
    char hash[65];
    int valid = 0;
    if (!payload || !signature || !content || content->type != AUTHLYX_STRING) {
        return 0;
    }
    manifest = ax_parse(payload, strlen(payload));
    if (!manifest || manifest->type != AUTHLYX_OBJECT) {
        authlyx_value_free(manifest);
        return 0;
    }
    if (ax_get(manifest, "issuedAt") || ax_get(manifest, "expiresAt")) {
        if (!ax_get_integer(manifest, "issuedAt", &issued) || !ax_get_integer(manifest, "expiresAt", &expires) ||
            issued > now + 30000 || expires <= now || expires <= issued) {
            goto done;
        }
    }
    if (ax_get(manifest, "minimumRevision")) {
        if (!ax_get_integer(manifest, "minimumRevision", &minimum) || !ax_get_integer(manifest, "revision", &current) ||
            current < minimum) {
            goto done;
        }
    }
    key = ax_keyset_find(&client->script_keys, ax_get_string(manifest, "keyId"));
    if (!key || !ax_verify_base64(signature, payload, strlen(payload), key)) {
        goto done;
    }
    ax_sha256_hex(content->string, content->length, hash);
    valid = ax_json_equal(ax_get(data, "manifest"), manifest) && ax_json_equal(ax_get(manifest, "appId"), client->app_id) &&
            ax_equal(ax_get_string(manifest, "name"), name) &&
            (revision < 0 || (ax_get_integer(manifest, "revision", &current) && current == revision)) &&
            ax_equal(ax_get_string(manifest, "sha256"), hash) && ax_get_integer(manifest, "bytes", &bytes) &&
            bytes == (int64_t)content->length;
done:
    authlyx_value_free(manifest);
    return valid;
}

static int ax_save_offline(authlyx_client *client, ax_outcome *outcome)
{
    authlyx_value *proof, *operation, *body, *record;
    const char *payload, *challenge_id;
    char *encoded, *signature;
    unsigned char raw[64];
    size_t length = 0;
    if (!client->token || !client->credential) {
        return ax_fail(outcome, "NOT_SIGNED_IN", "Sign in online before saving offline access.", "server");
    }
    if (!ax_request(client, "/v3/offline/challenge", ax_object(), 1, 0, outcome)) {
        return 0;
    }
    payload = ax_get_string(outcome->data, "payload");
    challenge_id = ax_get_string(outcome->data, "challengeId");
    if (!payload || !challenge_id) {
        return ax_fail(outcome, "OFFLINE_INVALID", "The offline permit could not be verified.", "security");
    }
    proof = ax_object();
    operation = ax_object();
    ax_set(operation, "action", ax_string("offlinePermit"));
    ax_set(operation, "sessionId", client->session_id ? authlyx_value_copy(client->session_id) : ax_null());
    ax_set(proof, "challenge", ax_string(payload));
    ax_set(proof, "operation", operation);
    encoded = ax_encode(proof, &length);
    authlyx_value_free(proof);
    if (!encoded) {
        return ax_fail(outcome, "OUT_OF_MEMORY", "Out of memory.", "client");
    }
    ax_ed25519_sign(raw, (const unsigned char *)encoded, length, client->seed, client->public_key);
    free(encoded);
    signature = ax_base64(raw, sizeof raw);
    body = ax_object();
    ax_set(body, "challengeId", ax_string(challenge_id));
    ax_set(body, "signature", ax_string(signature));
    free(signature);
    if (!ax_request(client, "/v3/offline/permit", body, 1, 0, outcome)) {
        return 0;
    }
    record = ax_object();
    ax_set(record, "appId", client->app_id ? authlyx_value_copy(client->app_id) : ax_null());
    ax_set(record, "identityId", client->identity_id ? authlyx_value_copy(client->identity_id) : ax_null());
    ax_set(record, "kind", authlyx_value_copy(ax_get(client->credential, "kind")));
    ax_set(record, "salt", authlyx_value_copy(ax_get(client->credential, "salt")));
    ax_set(record, "verifier", authlyx_value_copy(ax_get(client->credential, "verifier")));
    ax_set(record, "permit", authlyx_value_copy(outcome->data));
    ax_set_integer(record, "trustedTime", ax_now(client));
    ax_set_integer(record, "localTime", ax_wall());
    ax_set(record, "userData", authlyx_value_copy(client->user));
    if (!ax_record_ok(client, record)) {
        authlyx_value_free(record);
        return ax_fail(outcome, "OFFLINE_INVALID", "The offline permit could not be verified.", "security");
    }
    if (!client->slot || !ax_vault_save(client, client->slot, record)) {
        authlyx_value_free(record);
        return ax_fail(outcome, "STORAGE_INVALID", "Could not save protected offline state.", "storage");
    }
    authlyx_value_free(record);
    return 1;
}

static void ax_heartbeat_run(void *argument)
{
    authlyx_client *client = (authlyx_client *)argument;
    ax_lock(&client->lock);
    while (!client->closed) {
        double remaining;
        ax_outcome outcome;
        if (!client->token || client->logging_out || client->heartbeat_due <= 0) {
            ax_wait(&client->lock, 3600);
            continue;
        }
        remaining = client->heartbeat_due - ax_monotonic();
        if (remaining > 0) {
            ax_wait(&client->lock, remaining);
            continue;
        }
        ax_outcome_init(&outcome);
        client->heartbeat_due = 0;
        ax_session_check(client, &outcome);
        if (!outcome.success && client->token && client->heartbeat_due <= 0) {
            ax_schedule_heartbeat(client, 1);
        }
        ax_outcome_clear(&outcome);
    }
    ax_unlock(&client->lock);
}

static int ax_parse_endpoint(const char *value, int allow_local_http, char **endpoint)
{
    const char *scheme_end, *authority, *cursor, *host_start, *host_end;
    char scheme[8], host[256];
    size_t scheme_length, host_length, index;
    int secure, local;
    *endpoint = NULL;
    if (!value || !(scheme_end = strstr(value, "://"))) {
        return 0;
    }
    scheme_length = (size_t)(scheme_end - value);
    if (scheme_length == 0 || scheme_length >= sizeof scheme) {
        return 0;
    }
    for (index = 0; index < scheme_length; ++index) {
        char c = value[index];
        scheme[index] = (char)(c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c);
    }
    scheme[scheme_length] = '\0';
    authority = scheme_end + 3;
    for (cursor = authority; *cursor && *cursor != '/' && *cursor != '?' && *cursor != '#'; ++cursor) {
        if (*cursor == '@' || *cursor == ' ') {
            return 0;
        }
    }
    if (cursor == authority || (*cursor && strcmp(cursor, "/") != 0)) {
        return 0;
    }
    host_start = authority;
    if (*host_start == '[') {
        host_end = strchr(host_start, ']');
        if (!host_end || host_end > cursor) {
            return 0;
        }
        host_start++;
    } else {
        for (host_end = host_start; host_end < cursor && *host_end != ':'; ++host_end) {
        }
    }
    host_length = (size_t)(host_end - host_start);
    if (host_length == 0 || host_length >= sizeof host) {
        return 0;
    }
    for (index = 0; index < host_length; ++index) {
        char c = host_start[index];
        host[index] = (char)(c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c);
    }
    host[host_length] = '\0';
    secure = strcmp(scheme, "https") == 0;
    local = strcmp(host, "127.0.0.1") == 0 || strcmp(host, "localhost") == 0 || strcmp(host, "::1") == 0;
    if (!secure && !(allow_local_http && strcmp(scheme, "http") == 0 && local)) {
        return 0;
    }
    {
        char *netloc = ax_strndup(authority, (size_t)(cursor - authority));
        *endpoint = netloc ? ax_concat(scheme, "://", netloc, (const char *)NULL) : NULL;
        free(netloc);
    }
    return *endpoint != NULL;
}

void authlyx_options_init(authlyx_options *options)
{
    if (!options) {
        return;
    }
    memset(options, 0, sizeof *options);
    options->size = sizeof *options;
    options->endpoint = "https://api.authlyx.dev";
    options->request_timeout = 8.0;
    options->retry_limit = 2;
    options->heartbeat = AUTHLYX_HEARTBEAT_SERVER;
    options->allow_local_http = 1;
    options->update_prompt = 1;
}

static int ax_load_installation(authlyx_client *client)
{
    char *material = ax_concat(client->endpoint, "/\n", client->system_id, (const char *)NULL);
    char *hash = material ? ax_hash_of(material) : NULL;
    char *name = hash ? ax_concat("authlyx.v3.installation.", hash, (const char *)NULL) : NULL;
    char *saved = NULL;
    size_t saved_length = 0, seed_length = 0;
    unsigned char *seed = NULL;
    int loaded, ok = 0;
    free(material);
    free(hash);
    if (!name) {
        return 0;
    }
    loaded = client->store->load(client->store->context, name, &saved, &saved_length);
    if (loaded == 1 && saved) {
        char *text = ax_strndup(saved, saved_length);
        seed = text ? ax_unbase64(text, &seed_length) : NULL;
        ax_wipe_free(text);
        ok = seed && seed_length == 32;
        if (ok) {
            memcpy(client->seed, seed, 32);
        }
    } else if (loaded == 0) {
        char *encoded;
        ok = ax_random(client->seed, 32);
        encoded = ok ? ax_base64(client->seed, 32) : NULL;
        ok = encoded && client->store->save(client->store->context, name, encoded, strlen(encoded));
        ax_wipe_free(encoded);
    }
    if (seed) {
        ax_wipe(seed, seed_length);
        free(seed);
    }
    if (saved) {
        ax_wipe(saved, saved_length);
        free(saved);
    }
    free(name);
    if (!ok) {
        return 0;
    }
    ax_ed25519_public_key(client->public_key, client->seed);
    client->public_pem = ax_public_pem(client->public_key);
    ax_key_id(client->public_key, client->installation_hash);
    return client->public_pem != NULL;
}

static void ax_client_free(authlyx_client *client)
{
    free(client->app_key);
    free(client->version);
    free(client->endpoint);
    free(client->system_id);
    free(client->build_hash);
    free(client->prefix);
    free(client->public_pem);
    ax_keyset_free(&client->response_keys);
    ax_keyset_free(&client->offline_keys);
    ax_keyset_free(&client->script_keys);
    ax_http_destroy(client->http);
    if (client->owns_store) {
        authlyx_store_destroy(client->store);
    }
    ax_clear_token(client);
    authlyx_value_free(client->user);
    authlyx_value_free(client->offline);
    authlyx_value_free(client->app_id);
    authlyx_value_free(client->identity_id);
    authlyx_value_free(client->session_id);
    authlyx_value_free(client->credential);
    free(client->slot);
    ax_wipe(client->seed, sizeof client->seed);
    ax_mutex_destroy(&client->lock);
    free(client);
}

authlyx_client *authlyx_create(const char *app_key, const char *version, const authlyx_options *provided,
                               authlyx_result *error)
{
    authlyx_options options;
    authlyx_client *client;
    ax_outcome outcome;
    char *material;
    const char *problem = NULL;
    ax_outcome_init(&outcome);
    authlyx_options_init(&options);
    if (provided) {
        size_t size = provided->size && provided->size < sizeof options ? provided->size : sizeof options;
        memcpy(&options, provided, size);
        options.size = sizeof options;
    }
    if (!app_key || !*app_key || !version || !*version) {
        problem = "Provide your AppKey and app version.";
    } else if (!(options.request_timeout >= 0.1 && options.request_timeout <= 60)) {
        problem = "The request timeout must be between 0.1 and 60 seconds.";
    } else if (options.retry_limit < 0 || options.retry_limit > 5) {
        problem = "Retry limit must be between zero and five.";
    }
    if (problem) {
        ax_fail(&outcome, "CONFIG_INVALID", problem, "client");
        ax_finish(&outcome, error);
        return NULL;
    }
    client = (authlyx_client *)calloc(1, sizeof(authlyx_client));
    if (!client) {
        ax_fail(&outcome, "OUT_OF_MEMORY", "Out of memory.", "client");
        ax_finish(&outcome, error);
        return NULL;
    }
    ax_mutex_init(&client->lock);
    client->connection = "disconnected";
    client->budget = options.request_timeout;
    client->retry_limit = options.retry_limit;
    client->automatic = options.heartbeat == AUTHLYX_HEARTBEAT_SERVER;
    client->update_prompt = options.update_prompt;
    client->on_connection = options.on_connection;
    client->on_invalidated = options.on_session_invalidated;
    client->callback_context = options.callback_context;
    client->heartbeat_seconds = 600;
    client->jitter_seconds = 15;
    client->user = ax_object();
    client->app_key = ax_strdup(app_key);
    client->version = ax_strdup(version);
    client->build_hash = ax_strdup(options.build_hash ? options.build_hash : "");
    client->system_id = options.system_id ? ax_strdup(options.system_id) : ax_system_id();
    if (!ax_parse_endpoint(options.endpoint, options.allow_local_http, &client->endpoint)) {
        problem = "Use an HTTPS API origin. HTTP is limited to explicit loopback testing.";
    } else if (!client->system_id || !*client->system_id) {
        problem = "Provide a system ID through the system_id option.";
    } else if (!ax_keyset_load(&client->response_keys, options.response_keys ? options.response_keys : ax_default_response_keys,
                               options.response_keys ? options.response_key_count : 1, 1) ||
               !client->response_keys.count) {
        problem = "Provide at least one trusted response key.";
    } else if (!ax_keyset_load(&client->offline_keys, options.offline_keys ? options.offline_keys : ax_default_offline_keys,
                               options.offline_keys ? options.offline_key_count : 1, 1) ||
               !ax_keyset_load(&client->script_keys, options.script_keys ? options.script_keys : ax_default_script_keys,
                               options.script_keys ? options.script_key_count : 1, 0)) {
        problem = "The trusted keys could not be loaded.";
    }
    if (!problem) {
        client->store = options.store;
        if (!client->store) {
            client->store = authlyx_protected_store_create(NULL);
            client->owns_store = 1;
        }
        if (!client->store || !client->store->load || !client->store->save || !client->store->remove) {
            problem = "Supply a store with load, save and remove functions.";
        }
    }
    if (!problem && !(client->http = ax_http_create(options.ca_bundle))) {
        problem = "Could not initialize HTTPS.";
    }
    if (problem) {
        ax_fail(&outcome, "CONFIG_INVALID", problem, "client");
        ax_finish(&outcome, error);
        ax_client_free(client);
        return NULL;
    }
    material = ax_concat(client->endpoint, "/\n", client->app_key, "\n", client->system_id, (const char *)NULL);
    if (material) {
        char *hash = ax_hash_of(material);
        client->prefix = hash ? ax_concat("authlyx.v3.", hash, (const char *)NULL) : NULL;
        free(hash);
        free(material);
    }
    if (!client->prefix || !client->app_key || !client->version || !client->build_hash || !client->user ||
        !ax_load_installation(client)) {
        ax_fail(&outcome, "STORAGE_INVALID", "Protected SDK state could not be read or saved.", "storage");
        ax_finish(&outcome, error);
        ax_client_free(client);
        return NULL;
    }
    if (client->automatic) {
        client->heartbeat_started = ax_thread_start(&client->heartbeat, ax_heartbeat_run, client);
    }
    if (error) {
        ax_succeed(&outcome, "CREATED", "Client created.", NULL);
        ax_finish(&outcome, error);
    }
    return client;
}

void authlyx_destroy(authlyx_client *client)
{
    if (!client) {
        return;
    }
    ax_lock(&client->lock);
    client->closed = 1;
    client->heartbeat_due = 0;
    ax_clear_token(client);
    ax_reset_user(client);
    ax_state(client, "disposed");
    ax_signal(&client->lock);
    ax_unlock(&client->lock);
    if (client->heartbeat_started) {
        ax_thread_join(&client->heartbeat);
    }
    ax_client_free(client);
}

static int ax_invalid(authlyx_result *result, const char *message)
{
    ax_outcome outcome;
    ax_outcome_init(&outcome);
    ax_fail(&outcome, "INVALID_ARGUMENT", message, "client");
    return ax_finish(&outcome, result);
}

#define AX_REQUIRE(condition, message)                                                                                  \
    if (!(condition)) {                                                                                                 \
        return ax_invalid(result, message);                                                                             \
    }

static authlyx_value *ax_pair(const char *key, authlyx_value *value)
{
    authlyx_value *object = ax_object();
    ax_set(object, key, value);
    return object;
}

int authlyx_init(authlyx_client *client, authlyx_result *result)
{
    ax_outcome outcome;
    AX_REQUIRE(client, "Provide a client.");
    ax_outcome_init(&outcome);
    ax_lock(&client->lock);
    ax_initialize(client, &outcome);
    ax_unlock(&client->lock);
    return ax_finish(&outcome, result);
}

static int ax_sign_in_call(authlyx_client *client, const char *kind, const char *username, const char *password,
                           const char *license_key, authlyx_result *result)
{
    ax_outcome outcome;
    ax_outcome_init(&outcome);
    ax_lock(&client->lock);
    ax_sign_in(client, kind, username, password, license_key, &outcome);
    ax_unlock(&client->lock);
    return ax_finish(&outcome, result);
}

int authlyx_login(authlyx_client *client, const char *username, const char *password, authlyx_result *result)
{
    AX_REQUIRE(client && username, "Provide a username or license key.");
    if (!password) {
        return ax_sign_in_call(client, "license", "", "", username, result);
    }
    return ax_sign_in_call(client, "user", username, password, "", result);
}

int authlyx_license_login(authlyx_client *client, const char *license_key, authlyx_result *result)
{
    AX_REQUIRE(client && license_key, "Provide a license key.");
    return ax_sign_in_call(client, "license", "", "", license_key, result);
}

int authlyx_device_login(authlyx_client *client, authlyx_result *result)
{
    AX_REQUIRE(client, "Provide a client.");
    return ax_sign_in_call(client, "device", "", "", "", result);
}

int authlyx_register(authlyx_client *client, const char *username, const char *password, const char *license_key,
                     authlyx_result *result)
{
    AX_REQUIRE(client && username && password && license_key, "Provide a username, password and license key.");
    return ax_sign_in_call(client, "register", username, password, license_key, result);
}

static int ax_call(authlyx_client *client, const char *path, authlyx_value *data, int mode, authlyx_result *result)
{
    ax_outcome outcome;
    ax_outcome_init(&outcome);
    ax_lock(&client->lock);
    if (mode == 0) {
        ax_request(client, path, data, 1, 0, &outcome);
    } else {
        ax_protected(client, path, data, mode == 2, &outcome);
    }
    ax_unlock(&client->lock);
    return ax_finish(&outcome, result);
}

int authlyx_change_password(authlyx_client *client, const char *current_password, const char *new_password,
                            authlyx_result *result)
{
    authlyx_value *data;
    AX_REQUIRE(client && current_password && new_password, "Provide the current and new password.");
    data = ax_object();
    ax_set(data, "currentPassword", ax_string(current_password));
    ax_set(data, "newPassword", ax_string(new_password));
    return ax_call(client, "/v3/account/password", data, 0, result);
}

int authlyx_redeem_license(authlyx_client *client, const char *license_key, authlyx_result *result)
{
    AX_REQUIRE(client && license_key, "Provide a license key.");
    return ax_call(client, "/v3/licenses/redeem", ax_pair("licenseKey", ax_string(license_key)), 0, result);
}

int authlyx_log(authlyx_client *client, const char *message, authlyx_result *result)
{
    AX_REQUIRE(client && message, "Provide a log message.");
    return ax_call(client, "/v3/logs/add", ax_pair("message", ax_string(message)), 0, result);
}

int authlyx_get_variable(authlyx_client *client, const char *name, authlyx_result *result)
{
    ax_outcome outcome;
    AX_REQUIRE(client && name, "Provide a variable name.");
    ax_outcome_init(&outcome);
    ax_lock(&client->lock);
    if (ax_protected(client, "/v3/data/get", ax_pair("name", ax_string(name)), 1, &outcome)) {
        const authlyx_value *value = ax_get(outcome.data, "value");
        authlyx_value *copy = value ? authlyx_value_copy(value) : ax_null();
        authlyx_value_free(outcome.data);
        outcome.data = copy;
    }
    ax_unlock(&client->lock);
    return ax_finish(&outcome, result);
}

int authlyx_update_variable(authlyx_client *client, const char *name, const char *value, authlyx_result *result)
{
    authlyx_value *data;
    AX_REQUIRE(client && name && value, "Provide a variable name and value.");
    data = ax_object();
    ax_set(data, "name", ax_string(name));
    ax_set(data, "value", ax_string(value));
    return ax_call(client, "/v3/data/set", data, 1, result);
}

int authlyx_get_features(authlyx_client *client, authlyx_result *result)
{
    AX_REQUIRE(client, "Provide a client.");
    return ax_call(client, "/v3/features/list", ax_object(), 2, result);
}

int authlyx_get_feature(authlyx_client *client, const char *name, authlyx_result *result)
{
    AX_REQUIRE(client && name, "Provide a feature name.");
    return ax_call(client, "/v3/features/get", ax_pair("name", ax_string(name)), 2, result);
}

int authlyx_check_feature(authlyx_client *client, const char *name, authlyx_result *result)
{
    AX_REQUIRE(client && name, "Provide a feature name.");
    return ax_call(client, "/v3/features/check", ax_pair("name", ax_string(name)), 2, result);
}

int authlyx_get_all_metadata(authlyx_client *client, authlyx_result *result)
{
    AX_REQUIRE(client, "Provide a client.");
    return ax_call(client, "/v3/metadata/list", ax_object(), 2, result);
}

int authlyx_get_metadata(authlyx_client *client, const char *key, authlyx_result *result)
{
    AX_REQUIRE(client, "Provide a client.");
    return ax_call(client, "/v3/metadata/get", key ? ax_pair("key", ax_string(key)) : ax_object(), 2, result);
}

int authlyx_check_metadata(authlyx_client *client, const char *key, authlyx_result *result)
{
    AX_REQUIRE(client && key, "Provide a metadata key.");
    return ax_call(client, "/v3/metadata/check", ax_pair("key", ax_string(key)), 2, result);
}

int authlyx_set_metadata(authlyx_client *client, const char *key, const char *value, authlyx_result *result)
{
    authlyx_value *data;
    AX_REQUIRE(client && key && value, "Provide a metadata key and value.");
    data = ax_object();
    ax_set(data, "key", ax_string(key));
    ax_set(data, "value", ax_string(value));
    return ax_call(client, "/v3/metadata/set", data, 1, result);
}

int authlyx_set_metadata_json(authlyx_client *client, const char *key, const char *value_json, authlyx_result *result)
{
    authlyx_value *data, *value;
    AX_REQUIRE(client && key && value_json, "Provide a metadata key and JSON value.");
    value = authlyx_value_parse(value_json);
    AX_REQUIRE(value, "The metadata value must be valid JSON.");
    data = ax_object();
    ax_set(data, "key", ax_string(key));
    ax_set(data, "value", value);
    return ax_call(client, "/v3/metadata/set", data, 1, result);
}

int authlyx_send_webhook(authlyx_client *client, const char *event, const char *data_json, authlyx_result *result)
{
    authlyx_value *data, *payload;
    AX_REQUIRE(client && event, "Provide a webhook event.");
    payload = data_json ? authlyx_value_parse(data_json) : ax_object();
    AX_REQUIRE(payload, "The webhook data must be valid JSON.");
    data = ax_object();
    ax_set(data, "event", ax_string(event));
    ax_set(data, "data", payload);
    return ax_call(client, "/v3/webhooks/send", data, 1, result);
}

int authlyx_get_script(authlyx_client *client, const char *name, long revision, authlyx_result *result)
{
    ax_outcome outcome;
    authlyx_value *data;
    AX_REQUIRE(client && name, "Provide a script name.");
    ax_outcome_init(&outcome);
    data = ax_pair("name", ax_string(name));
    if (revision >= 0) {
        ax_set(data, "revision", ax_number((double)revision));
    }
    ax_lock(&client->lock);
    if (ax_protected(client, "/v3/scripts/get", data, 1, &outcome) &&
        !ax_valid_script(client, outcome.data, name, revision)) {
        ax_fail(&outcome, "SCRIPT_INVALID", "The script could not be verified.", "security");
    }
    ax_unlock(&client->lock);
    return ax_finish(&outcome, result);
}

int authlyx_check_session(authlyx_client *client, authlyx_result *result)
{
    ax_outcome outcome;
    AX_REQUIRE(client, "Provide a client.");
    ax_outcome_init(&outcome);
    ax_lock(&client->lock);
    ax_session_check(client, &outcome);
    ax_unlock(&client->lock);
    return ax_finish(&outcome, result);
}

int authlyx_save_offline_access(authlyx_client *client, authlyx_result *result)
{
    ax_outcome outcome;
    AX_REQUIRE(client, "Provide a client.");
    ax_outcome_init(&outcome);
    ax_lock(&client->lock);
    ax_save_offline(client, &outcome);
    ax_unlock(&client->lock);
    return ax_finish(&outcome, result);
}

int authlyx_logout(authlyx_client *client, authlyx_result *result)
{
    ax_outcome outcome;
    AX_REQUIRE(client, "Provide a client.");
    ax_outcome_init(&outcome);
    ax_lock(&client->lock);
    client->logging_out = 1;
    ax_schedule_heartbeat(client, 0);
    if (!client->token || ax_request(client, "/v3/session/logout", ax_object(), 1, 0, &outcome)) {
        ax_succeed(&outcome, "SIGNED_OUT", "Signed out.", NULL);
    }
    ax_clear_token(client);
    ax_reset_user(client);
    ax_clear_offline(client);
    free(client->slot);
    client->slot = NULL;
    authlyx_value_free(client->credential);
    client->credential = NULL;
    ax_unlock(&client->lock);
    return ax_finish(&outcome, result);
}

int authlyx_has_access(authlyx_client *client)
{
    int access;
    if (!client) {
        return 0;
    }
    ax_lock(&client->lock);
    access = !client->closed && !client->logging_out &&
             ((client->token && client->deadline > ax_now(client)) || ax_offline_ready(client));
    ax_unlock(&client->lock);
    return access;
}

int authlyx_has_offline_access(authlyx_client *client)
{
    int available = 0;
    if (!client) {
        return 0;
    }
    ax_lock(&client->lock);
    if (client->offline_session) {
        available = ax_offline_ready(client);
    } else {
        authlyx_value *slots = ax_vault_slots(client);
        size_t index;
        for (index = 0; slots && !available && index < slots->count; ++index) {
            authlyx_value *record = ax_vault_load(client, slots->members[index].value->string);
            available = ax_record_ok(client, record);
            authlyx_value_free(record);
        }
        authlyx_value_free(slots);
    }
    ax_unlock(&client->lock);
    return available;
}

const char *authlyx_connection(authlyx_client *client)
{
    return client ? client->connection : "disposed";
}

authlyx_value *authlyx_user_data(authlyx_client *client)
{
    authlyx_value *copy;
    if (!client) {
        return NULL;
    }
    ax_lock(&client->lock);
    copy = authlyx_value_copy(client->user);
    ax_unlock(&client->lock);
    return copy;
}

char *authlyx_user_string(authlyx_client *client, const char *key)
{
    char *text;
    if (!client || !key) {
        return NULL;
    }
    ax_lock(&client->lock);
    text = authlyx_value_text(ax_get(client->user, key));
    ax_unlock(&client->lock);
    return text;
}

#endif
