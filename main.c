#include <gtk/gtk.h>

// static void
// print_hello (GtkWidget *widget,
//              gpointer   data)
// {
//   g_print ("Hello World\n");
// }

static void
activate (GtkApplication *app,
          gpointer        user_data)
{
  GtkCssProvider *provider = gtk_css_provider_new();
  gtk_css_provider_load_from_string (
    provider,
    ".board {"
    "  background-color: #fceff8ff;"
    "  border: 2px solid #88c0d0;"
    "}"
    ".cell {"
    "  border: 1px solid #4c566a;"
    "  background-color: #3b4252;"
    "}"
    ".cell.light {"
    "  background-color: #d8dee9;"
    "}"
    ".cell.dark {"
    "  background-color: #4c566a;"
    "}"
    "label {"
    "  color: #000000;"
    "  font-weight: bold;"
    "}"
  );

  gtk_style_context_add_provider_for_display(
      gdk_display_get_default(),
      GTK_STYLE_PROVIDER(provider),
      GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
  );

  GtkWidget *window;
  GtkWidget *grid;

  /* create a new window, and set its title */
  window = gtk_application_window_new (app);
  gtk_window_set_title (GTK_WINDOW (window), "Window");

  /* Here we construct the container that is going pack our buttons */
  grid = gtk_grid_new ();

  gtk_widget_add_css_class (
    grid,
    "board"
  );

  for (int y = 0; y < 8; y++) {
    for (int x = 0; x < 8; x++) {
        GtkWidget *cell = gtk_frame_new(NULL);
        GtkWidget *label = gtk_label_new("teste");

        gtk_frame_set_child(GTK_FRAME(cell), label);

        gtk_widget_set_size_request(cell, 64, 64);

        gtk_widget_add_css_class(cell, "cell");
        gtk_widget_add_css_class(cell, (x + y) % 2 ? "dark" : "light");

        gtk_grid_attach(GTK_GRID(grid), cell, x, y, 1, 1);
    }
}

  gtk_window_set_child (GTK_WINDOW (window), grid);

  gtk_window_present (GTK_WINDOW (window));
}

int
main (int    argc,
      char **argv)
{
  GtkApplication *app;
  int status;

  app = gtk_application_new ("org.gtk.example", G_APPLICATION_DEFAULT_FLAGS);
  g_signal_connect (app, "activate", G_CALLBACK (activate), NULL);
  status = g_application_run (G_APPLICATION (app), argc, argv);
  g_object_unref (app);

  return status;
}
