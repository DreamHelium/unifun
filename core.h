#ifndef UNIFUN_CORE_H
#define UNIFUN_CORE_H

#include <glib.h>

G_BEGIN_DECLS

void translation_init(const char* prog_name);
gunichar* unifun_get_text(const char* text, gsize* len);
gchar* unifun_get_utf8(gunichar c);
gchar* unifun_get_utf16(gunichar c);

G_END_DECLS

#endif //UNIFUN_CORE_H