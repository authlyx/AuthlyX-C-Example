#if defined(_WIN32) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif

#include "authlyx.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#include <conio.h>
#include <io.h>
#include <wchar.h>
#include <windows.h>
#define AX_IS_TERMINAL() (_isatty(_fileno(stdin)) && _isatty(_fileno(stdout)))
#else
#include <termios.h>
#include <unistd.h>
#define AX_IS_TERMINAL() (isatty(STDIN_FILENO) && isatty(STDOUT_FILENO))
#endif

#define LINE_SIZE 512

static int interactive;

static void title(const char *text)
{
    if (interactive) {
        printf("\033[2J\033[H");
    }
    printf("AuthlyX  |  C example\n\n%s\n\n", text);
}

static void ask(const char *label, char *line)
{
    size_t length;
    printf("%s: ", label);
    fflush(stdout);
    if (!fgets(line, LINE_SIZE, stdin)) {
        exit(0);
    }
    length = strlen(line);
    while (length && (line[length - 1] == '\n' || line[length - 1] == '\r' || line[length - 1] == ' ')) {
        line[--length] = '\0';
    }
}

static void ask_password(char *line)
{
#if defined(_WIN32)
    size_t length = 0;
    int c;
    if (!interactive) {
        ask("Password", line);
        return;
    }
    printf("Password: ");
    while ((c = _getwch()) != '\r' && c != '\n' && c != WEOF) {
        if (c == '\b') {
            if (length) {
                length--;
            }
        } else if (c >= 32 && c < 127 && length + 1 < LINE_SIZE) {
            line[length++] = (char)c;
        }
    }
    line[length] = '\0';
    printf("\n");
#else
    struct termios saved, hidden;
    if (!interactive || tcgetattr(STDIN_FILENO, &saved) != 0) {
        ask("Password", line);
        return;
    }
    hidden = saved;
    hidden.c_lflag &= (tcflag_t)~ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &hidden);
    ask("Password", line);
    tcsetattr(STDIN_FILENO, TCSANOW, &saved);
    printf("\n");
#endif
}

static void row(const char *label, const char *value)
{
    printf("  %-16s%s\n", label, value && *value ? value : "-");
}

static void row_value(const char *label, const authlyx_value *value)
{
    char *text;
    if (authlyx_value_type(value) == AUTHLYX_BOOL) {
        row(label, authlyx_value_bool(value) ? "Yes" : "No");
        return;
    }
    text = authlyx_value_text(value);
    row(label, text);
    authlyx_free(text);
}

static void row_user(authlyx_client *app, const char *label, const char *key)
{
    char *text = authlyx_user_string(app, key);
    row(label, text);
    authlyx_free(text);
}

static void row_time(authlyx_client *app, const char *label, const char *key)
{
    char *text = authlyx_user_string(app, key);
    char formatted[32];
    if (text && strlen(text) >= 16) {
        snprintf(formatted, sizeof formatted, "%.10s %.5s UTC", text, text + 11);
        row(label, formatted);
    } else {
        row(label, text);
    }
    authlyx_free(text);
}

static void expiry(authlyx_client *app, char *output, size_t size)
{
    char *text = authlyx_user_string(app, "expiry");
    snprintf(output, size, "%.10s", text ? text : "Never");
    authlyx_free(text);
}

static void show_list(const char *heading, const authlyx_value *values, const char *empty)
{
    size_t index, count = authlyx_value_size(values);
    printf("%s\n", heading);
    if (!count) {
        printf("  %s\n", empty);
        return;
    }
    for (index = 0; index < count; ++index) {
        row_value(authlyx_value_key(values, index), authlyx_value_at(values, index));
    }
}

static void show_account(authlyx_client *app)
{
    char *type = authlyx_user_string(app, "type");
    char *license = authlyx_user_string(app, "licenseKey");
    char *limit = authlyx_user_string(app, "deviceLimit");
    char ends[16];
    const char *label = "Username";
    if (type && strcmp(type, "license") == 0) {
        label = "License key";
    } else if (type && strcmp(type, "device") == 0) {
        label = "Device";
    }
    title("Account details");
    row_user(app, label, "name");
    if ((!type || strcmp(type, "license") != 0) && license && *license) {
        row("License key", license);
    }
    row_user(app, "Email", "email");
    row_user(app, "Plan", "plan");
    expiry(app, ends, sizeof ends);
    row("Expires", ends);
    row("Device limit", limit && strcmp(limit, "0") == 0 ? "Unlimited" : limit);
    row_time(app, "Registered", "registeredAt");
    row_time(app, "Last sign-in", "lastLogin");
    row_user(app, "System ID", "systemId");
    row_user(app, "IP address", "ipAddress");
    row_user(app, "Country", "country");
    authlyx_free(type);
    authlyx_free(license);
    authlyx_free(limit);
}

static void report(const char *heading, const authlyx_result *result)
{
    title(heading);
    printf("%s\n", result->message);
}

static int connect_app(authlyx_client *app, char *notice)
{
    char line[LINE_SIZE];
    for (;;) {
        authlyx_result result;
        title("Connecting...");
        if (authlyx_init(app, &result)) {
            snprintf(notice, LINE_SIZE, "%s", strcmp(result.code, "OFFLINE_MODE") == 0 ? result.message : "");
            authlyx_result_free(&result);
            return 1;
        }
        title("Could not connect");
        printf("%s\n\n  1  Try again\n  0  Exit\n\n", result.message);
        authlyx_result_free(&result);
        ask("Choose", line);
        if (strcmp(line, "1") != 0) {
            return 0;
        }
    }
}

static int sign_in(authlyx_client *app, char *notice)
{
    char choice[LINE_SIZE], username[LINE_SIZE], password[LINE_SIZE];
    authlyx_result result;
    int ok;
    title("Sign in");
    if (*notice) {
        printf("%s\n\n", notice);
    }
    printf("  1  Username and password\n  2  License key\n  3  This device\n  0  Exit\n\n");
    ask("Choose", choice);
    if (!*choice || strcmp(choice, "0") == 0) {
        return 0;
    }
    if (strcmp(choice, "1") == 0) {
        ask("Username", username);
        ask_password(password);
        ok = authlyx_login(app, username, password, &result);
        memset(password, 0, sizeof password);
    } else if (strcmp(choice, "2") == 0) {
        ask("License key", username);
        ok = authlyx_license_login(app, username, &result);
    } else if (strcmp(choice, "3") == 0) {
        ok = authlyx_device_login(app, &result);
    } else {
        snprintf(notice, LINE_SIZE, "Choose 1, 2, 3 or 0.");
        return 1;
    }
    snprintf(notice, LINE_SIZE, "%s", ok ? "" : result.message);
    authlyx_result_free(&result);
    return 1;
}

static int main_menu(authlyx_client *app, char *notice)
{
    char choice[LINE_SIZE], name[LINE_SIZE], value[LINE_SIZE], heading[LINE_SIZE], ends[16];
    char *user = authlyx_user_string(app, "name");
    char *plan = authlyx_user_string(app, "plan");
    authlyx_result result;
    int ok = 1;
    expiry(app, ends, sizeof ends);
    snprintf(heading, sizeof heading, "Signed in as %s  |  %s plan  |  Expires %s", user ? user : "-", plan ? plan : "-", ends);
    authlyx_free(user);
    authlyx_free(plan);
    title(heading);
    if (*notice) {
        printf("%s\n\n", notice);
    }
    printf("  1  Account details          6  Check session\n"
           "  2  Read a variable          7  Send a log\n"
           "  3  Update a variable        8  Save offline access\n"
           "  4  Features and metadata    9  Sign out\n"
           "  5  Fetch a script           0  Exit\n\n");
    ask("Choose", choice);
    *notice = '\0';
    memset(&result, 0, sizeof result);
    if (!*choice || strcmp(choice, "0") == 0) {
        return 0;
    } else if (strcmp(choice, "1") == 0) {
        show_account(app);
    } else if (strcmp(choice, "2") == 0) {
        ask("Variable name", name);
        if ((ok = authlyx_get_variable(app, name, &result)) != 0) {
            title("Variable");
            row("Name", name);
            row_value("Value", result.data);
        }
    } else if (strcmp(choice, "3") == 0) {
        ask("Variable name", name);
        ask("New value", value);
        if ((ok = authlyx_update_variable(app, name, value, &result)) != 0) {
            report("Update a variable", &result);
        }
    } else if (strcmp(choice, "4") == 0) {
        authlyx_result metadata;
        memset(&metadata, 0, sizeof metadata);
        if ((ok = authlyx_get_features(app, &result)) != 0) {
            if (authlyx_get_all_metadata(app, &metadata)) {
                title("Features and metadata");
                show_list("Features", authlyx_value_get(result.data, "features"), "No features on this plan.");
                printf("\n");
                show_list("Metadata", authlyx_value_get(metadata.data, "metadata"), "No metadata.");
                authlyx_result_free(&metadata);
            } else {
                authlyx_result_free(&result);
                result = metadata;
                ok = 0;
            }
        }
    } else if (strcmp(choice, "5") == 0) {
        ask("Script name", name);
        if ((ok = authlyx_get_script(app, name, -1, &result)) != 0) {
            snprintf(heading, sizeof heading, "Script: %s", name);
            title(heading);
            printf("%s\n", authlyx_value_string(authlyx_value_get(result.data, "content")));
        }
    } else if (strcmp(choice, "6") == 0) {
        if ((ok = authlyx_check_session(app, &result)) != 0) {
            report("Session", &result);
        }
    } else if (strcmp(choice, "7") == 0) {
        ask("Log message", value);
        if ((ok = authlyx_log(app, value, &result)) != 0) {
            report("Send a log", &result);
        }
    } else if (strcmp(choice, "8") == 0) {
        if ((ok = authlyx_save_offline_access(app, &result)) != 0) {
            report("Offline access", &result);
        }
    } else if (strcmp(choice, "9") == 0) {
        authlyx_logout(app, &result);
        authlyx_result_free(&result);
        snprintf(notice, LINE_SIZE, "You are signed out.");
        return 1;
    } else {
        snprintf(notice, LINE_SIZE, "Choose one of the listed options.");
        return 1;
    }
    if (!ok) {
        report("Something went wrong", &result);
    }
    authlyx_result_free(&result);
    printf("\n");
    ask("Press Enter to go back", value);
    return 1;
}

int main(void)
{
    authlyx_result error;
    authlyx_client *app;
    char notice[LINE_SIZE];
    int running;
#if defined(_WIN32)
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    SetConsoleOutputCP(CP_UTF8);
    if (GetConsoleMode(output, &mode)) {
        SetConsoleMode(output, mode | 0x0004);
    }
#endif
    interactive = AX_IS_TERMINAL();
    app = authlyx_create("test_09f6d82a741beb5078fbb11b49c178b3e03ec556a5d130fc", "1.0.0", NULL, &error);
    if (!app) {
        printf("%s\n", error.message);
        authlyx_result_free(&error);
        return 1;
    }
    authlyx_result_free(&error);
    notice[0] = '\0';
    running = connect_app(app, notice);
    while (running) {
        running = authlyx_has_access(app) ? main_menu(app, notice) : sign_in(app, notice);
    }
    authlyx_destroy(app);
    return 0;
}
