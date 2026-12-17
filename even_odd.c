#include <gtk/gtk.h>
#include <stdio.h>

GtkWidget *entry;
GtkWidget *result_label;

void check_number(GtkWidget *widget, gpointer data)
{
    int n, result;
    const char *input = gtk_entry_get_text(GTK_ENTRY(entry));

    if (sscanf(input, "%d", &n) != 1) {
        gtk_label_set_text(GTK_LABEL(result_label),
                           "Please enter a valid number!");
        return;
    }

    __asm__ volatile
    (
        "movl %1, %%eax;"
        "andl $1, %%eax;"
        "movl %%eax, %0;"
        : "=r" (result)
        : "r" (n)
        : "%eax"
    );

    if (result == 1)
        gtk_label_set_text(GTK_LABEL(result_label), "ODD NUMBER");
    else
        gtk_label_set_text(GTK_LABEL(result_label), "EVEN NUMBER");
}

void clear_fields(GtkWidget *widget, gpointer data)
{
    gtk_entry_set_text(GTK_ENTRY(entry), "");
    gtk_label_set_text(GTK_LABEL(result_label), "Result will appear here");
}

int main(int argc, char *argv[])
{
    gtk_init(&argc, &argv);

    GtkWidget *window;
    GtkWidget *box;
    GtkWidget *title;
    GtkWidget *check_button;
    GtkWidget *clear_button;

    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Even or Odd Checker");
    gtk_window_set_default_size(GTK_WINDOW(window), 400, 300);
    gtk_window_set_position(GTK_WINDOW(window), GTK_WIN_POS_CENTER);

    g_signal_connect(window, "destroy",
                     G_CALLBACK(gtk_main_quit), NULL);

    box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_container_set_border_width(GTK_CONTAINER(box), 25);
    gtk_container_add(GTK_CONTAINER(window), box);

    title = gtk_label_new("EVEN / ODD CHECKER");
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 10);

    entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry),
                                   "Enter an integer");
    gtk_box_pack_start(GTK_BOX(box), entry, FALSE, FALSE, 5);

    check_button = gtk_button_new_with_label("CHECK");
    gtk_box_pack_start(GTK_BOX(box), check_button, FALSE, FALSE, 5);

    result_label = gtk_label_new("Result will appear here");
    gtk_box_pack_start(GTK_BOX(box), result_label, FALSE, FALSE, 10);

    clear_button = gtk_button_new_with_label("CLEAR");
    gtk_box_pack_start(GTK_BOX(box), clear_button, FALSE, FALSE, 5);

    g_signal_connect(check_button, "clicked",
                     G_CALLBACK(check_number), NULL);

    g_signal_connect(clear_button, "clicked",
                     G_CALLBACK(clear_fields), NULL);

    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}
