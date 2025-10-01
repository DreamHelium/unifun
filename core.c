#include "core.h"
#include <locale.h>
#include <libintl.h>
#include "dhutil/dh_file_util.h"

static gboolean set_locale_to_utf8();

static gboolean translation_inited = FALSE;

void translation_init(const char *prog_name) {
    if (!translation_inited) {
        char *dir = dh_file_get_current_program_dir(prog_name);
        set_locale_to_utf8();
        char *locale_dir = g_strconcat(dir, G_DIR_SEPARATOR_S, "locale", NULL);
#ifdef LOCALEDIR
        bindtextdomain("unifun", LOCALEDIR);
#else
        bindtextdomain("unifun", locale_dir);
#endif
        /* Force the output for UTF-8 */
        bind_textdomain_codeset("unifun", "UTF-8");
        textdomain("unifun");
        g_free(locale_dir);
        g_free(dir);
    }
}

gunichar *unifun_get_text(const char *text, gsize *len) {
    gunichar *ret = NULL;
    *len = 0;
    for (; *text; text = g_utf8_next_char(text)) {
        gunichar c = g_utf8_get_char(text);
        ret = g_realloc(ret, sizeof(gunichar) * (*len + 1));
        ret[*len] = c;
        (*len)++;
    }
    return ret;
}

gchar *unifun_get_utf8(gunichar c) {
    char real_str[7] = {};
    g_unichar_to_utf8(c, real_str);
    gsize len = strlen(real_str);
    GString *str = g_string_new("");
    for (gsize i = 0; i < len; i++) {
        g_string_append_printf(str, "%2X ", (guint8)real_str[i]);
    }
    return g_string_free_and_steal(str);
}

gchar * unifun_get_utf16(gunichar c) {
    char utf8_str[7] = {};
    g_unichar_to_utf8(c, utf8_str);
    gunichar2* utf16_str = g_utf8_to_utf16(utf8_str, strlen(utf8_str), NULL, NULL, NULL);
    gunichar2* utf16_str_p = utf16_str;
    GString *str = g_string_new("");
    for (; *utf16_str ; utf16_str++) {
        g_string_append_printf(str, "%X ", *utf16_str);
    }
    g_free(utf16_str_p);
    return g_string_free_and_steal(str);
}

static gboolean set_locale_to_utf8() {
    /* First get the locale of the current environment */
    gchar *current_locale = setlocale(LC_CTYPE, "");
    if (g_str_has_suffix(current_locale, "UTF-8") ||
        g_str_has_suffix(current_locale, "utf-8") ||
        g_str_has_suffix(current_locale, ".65001")
    ) {
        /* We don't need to change anything */
        setlocale(LC_MESSAGES, "");
        return TRUE;
    } else if (current_locale) {
        current_locale = g_strdup(current_locale);
        gchar *current_locale_d = current_locale;
        while (current_locale_d) {
            if (*current_locale_d == '.' || *current_locale_d == 0)
                break;
            current_locale_d++;
        }
        if (current_locale_d && *current_locale_d == '.')
            *current_locale_d = 0;
        /* Set new locale */
        gchar *new_locale = NULL;
#ifdef G_OS_WIN32
        new_locale = g_strconcat(current_locale, ".65001", NULL);
#else
        new_locale = g_strconcat(current_locale, ".UTF-8", NULL);
#endif
        g_free(current_locale);
        current_locale = setlocale(LC_CTYPE, new_locale);

        /* confirm success */
        if (current_locale) {
            if (g_str_equal(current_locale, new_locale)) {
                setlocale(LC_MESSAGES, "");
                g_free(new_locale);
                return TRUE;
            } else {
                g_free(new_locale);
                return FALSE;
            }
        } else {
            g_free(new_locale);
            return FALSE;
        }
    } else return FALSE;
}
