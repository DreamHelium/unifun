#include <adwaita.h>
#include <glib/gi18n.h>
#include "shuffle.h"
#include "core.h"

static GtkWidget *valid_tip; /* Show whether the text is the valid UTF-8 */
static GtkWidget *text_layout;
static GPtrArray *texts;
static GtkWidget *entry;
static GtkWidget *indicate_label;

static void text_changed_cb(GtkEditable *self, gpointer user_data);

static void
enter_test(GtkEventControllerMotion *self, gdouble x, gdouble y, gpointer user_data) {
    GtkWidget *widget = gtk_event_controller_get_widget(GTK_EVENT_CONTROLLER(self));
    const gchar *text = gtk_label_get_text(GTK_LABEL(widget));
    gunichar c = g_utf8_get_char(text);

    GString *str = g_string_new(text);
    char *utf8 = unifun_get_utf8(c);
    g_string_append_printf(str, "\nUTF-8:%s", utf8);
    g_free(utf8);
    char *utf16 = unifun_get_utf16(c);
    g_string_append_printf(str, "\nUTF-16: %s\nUTF-32: %X", utf16, c);
    g_free(utf16);

    char *real_str = g_string_free_and_steal(str);
    gtk_label_set_text(GTK_LABEL(indicate_label), real_str);
    g_free(real_str);
}

static void make_random(GtkButton *self, gpointer user_data) {
    const char *text = gtk_editable_get_text(GTK_EDITABLE(entry));
    gboolean valid = g_utf8_validate(text, -1, NULL);
    if (valid) {
        gsize len = 0;
        gunichar *values = unifun_get_text(text, &len);
        unifun_unichar_shuffle(values, len);
        GString *str = g_string_new("");
        for (int i = 0; i < len; i++) {
            char tmp_str[7] = {};
            g_unichar_to_utf8(values[i], tmp_str);
            g_string_append(str, tmp_str);
        }
        char *real_str = g_string_free_and_steal(str);
        GtkEntryBuffer *buffer = gtk_entry_buffer_new(real_str, -1);
        gtk_entry_set_buffer(GTK_ENTRY(entry), buffer);
        g_free(values);
        text_changed_cb(GTK_EDITABLE(entry), NULL);
    }
}

static void make_ud(GtkButton *self, gpointer user_data) {
    const char *text = gtk_editable_get_text(GTK_EDITABLE(entry));
    gboolean valid = g_utf8_validate(text, -1, NULL);
    if (valid) {
        gsize len = 0;
        gunichar *values = unifun_get_text(text, &len);
        GString *str = g_string_new("");
        for (int i = len - 1; i >= 0; i--) {
            char tmp_str[7] = {};
            g_unichar_to_utf8(values[i], tmp_str);
            g_string_append(str, tmp_str);
        }
        char *real_str = g_string_free_and_steal(str);
        GtkEntryBuffer *buffer = gtk_entry_buffer_new(real_str, -1);
        gtk_entry_set_buffer(GTK_ENTRY(entry), buffer);
        g_free(values);
        text_changed_cb(GTK_EDITABLE(entry), NULL);
    }
}

static void text_changed_cb(GtkEditable *self, gpointer user_data) {
    const char *text = gtk_editable_get_text(GTK_EDITABLE(self));
    gboolean valid = g_utf8_validate(text, -1, NULL);
    if (valid) {
        gtk_label_set_text(GTK_LABEL(valid_tip), _("This is a valid UTF-8 string."));
        for (int i = 0; i < texts->len; i++) {
            gtk_box_remove(GTK_BOX(text_layout), texts->pdata[i]);
        }
        g_ptr_array_remove_range(texts, 0, texts->len);

        gsize len = 0;
        gunichar *values = unifun_get_text(text, &len);
        for (int i = 0; i < len; i++) {
            gchar buf[7] = {};
            g_unichar_to_utf8(values[i], buf);
            GtkWidget *label = gtk_label_new("");

            char *markup = g_markup_printf_escaped(
                "<span background=\"#00ba00\" font-family=\"mono\" size=\"200%%\">%s</span>", buf);

            gtk_label_set_markup(GTK_LABEL(label), markup);
            g_free(markup);
            gtk_box_append(GTK_BOX(text_layout), label);
            g_ptr_array_add(texts, label);

            GtkEventController *motion = gtk_event_controller_motion_new();
            gtk_widget_add_controller(label, GTK_EVENT_CONTROLLER(motion));
            g_signal_connect(motion, "enter", G_CALLBACK(enter_test), NULL);
        }
        g_free(values);
    } else gtk_label_set_text(GTK_LABEL(valid_tip), _("This is not a valid UTF-8 string."));
}

static void gtk_app_activate(GtkApplication *app, gpointer user_data) {
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Unifun");
    GtkWidget *header_bar = gtk_header_bar_new();
    gtk_window_set_titlebar(GTK_WINDOW(window), header_bar);

    GtkWidget *layout = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    GtkWidget *input_label = gtk_label_new(_("Please input the text you want:"));
    entry = gtk_entry_new();
    g_signal_connect(GTK_EDITABLE(entry), "changed", G_CALLBACK(text_changed_cb), NULL);
    valid_tip = gtk_label_new(_(""));
    text_layout = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_box_set_homogeneous(GTK_BOX(text_layout), TRUE);
    GtkWidget *text_label = gtk_label_new(_("Texts:"));
    GtkWidget *tip_label = gtk_label_new(_("Information:"));

    texts = g_ptr_array_new();

    indicate_label = gtk_label_new("");

    gtk_box_append(GTK_BOX(layout), input_label);
    gtk_box_append(GTK_BOX(layout), entry);
    gtk_box_append(GTK_BOX(layout), valid_tip);
    gtk_box_append(GTK_BOX(layout), text_layout);
    gtk_box_append(GTK_BOX(layout), tip_label);
    gtk_box_append(GTK_BOX(layout), indicate_label);

    gtk_box_append(GTK_BOX(text_layout), text_label);

    GtkWidget *button_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_append(GTK_BOX(layout), button_box);
    GtkWidget *random_button = gtk_button_new_with_mnemonic(_("Make _Random"));
    GtkWidget *ud_button = gtk_button_new_with_mnemonic(_("Make _Upside Down"));
    g_signal_connect(random_button, "clicked", G_CALLBACK(make_random), NULL);
    g_signal_connect(ud_button, "clicked", G_CALLBACK(make_ud), NULL);
    gtk_box_append(GTK_BOX(button_box), random_button);
    gtk_box_append(GTK_BOX(button_box), ud_button);

    gtk_window_set_child(GTK_WINDOW(window), layout);

    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char *argv[]) {
    translation_init(argv[0]);
    AdwApplication *app;
    int status;
#ifdef GLIB_AVAILABLE_IN_2_74
    app = adw_application_new("cn.dh.dhlrc", G_APPLICATION_DEFAULT_FLAGS);
#else
    app = adw_application_new("cn.dh.dhlrc", G_APPLICATION_FLAGS_NONE);
#endif
    g_signal_connect(app, "activate", G_CALLBACK (gtk_app_activate), NULL);
    status = g_application_run(G_APPLICATION(app), argc, argv);

    g_object_unref(app);

    return status;
}
