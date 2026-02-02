// #include <cstdlib>
#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include "piece.h"
#include "style.h"
#include "state.h"

// initial table positions
uint64_t occupied = 0xFFFF00000000FFFFULL;

static const char * pieces_char[] = {
    "♟", "♜", "♞", "♝", "♛", "♚"
};

char *int_to_str(int v, char *buf, size_t size) {
    snprintf(buf, size, "%d", v);
    return buf;
}

typedef struct {
  uint8_t x;
  uint8_t y;
} Coords;

static void
checkIfpiece (GtkButton *button,
             gpointer   data)
{
  AppState * state = data;

  if(state->selected == 0){

    uint8_t pos = GPOINTER_TO_INT(
      g_object_get_data(G_OBJECT(button), "pos")
    );

    uint8_t x = (pos >> 3) & 0x07;
    uint8_t y = pos & 0x07;

    printf("x=%d y=%d\n", x, y);

    Piece * piece = getItemAtCoords(state->list, x, y); 

    if(piece){
      state->selected = 1;

      calcMoves(state, piece);

      g_print("piece->x: %d piece->y: %d\n", (piece->position_color_moved >> 3) & 0x07, piece->position_color_moved & 0x07);
    }
  }else{
    
  }

  
}


static void
activate (GtkApplication *app, gpointer user_data)
{
  load_css();

  GtkWidget *window;
  GtkWidget *grid; 
  AppState * state = user_data;

  /* create a new window, and set its title */
  window = gtk_application_window_new (app);
  gtk_window_set_title (GTK_WINDOW (window), "Window");
  gtk_window_set_resizable (GTK_WINDOW (window), false);

  /* Here we construct the container that is going pack our buttons */
  grid = gtk_grid_new ();

  gtk_widget_add_css_class (grid, "board");

  for (int x = 0; x < 8; x++) {
    for (int y = 0; y < 8; y++) {
      GtkWidget *cell = gtk_frame_new(NULL);

      // GtkWidget * label = gtk_label_new("");

      GtkWidget * button = gtk_button_new_with_label ("");
      gtk_widget_add_css_class(button, "button");


      if (x == 0) {
        Piece * piece = getItemAtPosition(state->list, y);
        gtk_button_set_label(GTK_BUTTON (button), pieces_char[piece->type]);
      }

      if(x == 1){
        gtk_button_set_label(GTK_BUTTON (button), pieces_char[0]);
      }

      if(x == 6){
        gtk_button_set_label(GTK_BUTTON (button), pieces_char[0]);
        gtk_widget_add_css_class(button, "white");
      }

      if(x == 7){
        Piece * piece = getItemAtPosition(state->list, 24+y);
        gtk_button_set_label(GTK_BUTTON (button), pieces_char[piece->type]);
        gtk_widget_add_css_class(button, "white");
      }
      
      __uint8_t pos = (x << 3) | y;

      // g_print("%d \n", (pos >> 3) & 0x07);

      gtk_frame_set_child(GTK_FRAME (cell), GTK_WIDGET (button));
      gtk_widget_set_size_request(cell, 64, 64);

      g_object_set_data(
        G_OBJECT(button),
        "pos",
        GINT_TO_POINTER(pos)
      );

      g_signal_connect (button, "clicked", G_CALLBACK (checkIfpiece), state);

      gtk_widget_add_css_class(cell, "cell");
      gtk_widget_add_css_class(cell, (y + x) % 2 ? "dark" : "light");

      gtk_grid_attach(GTK_GRID(grid), cell, y, x, 1, 1);
    }
  }
  
  gtk_window_set_child (GTK_WINDOW (window), grid);

  gtk_window_present (GTK_WINDOW (window));
  
}

int
main (int    argc,
      char **argv)
{
  GtkApplication * app;
  int status;

  AppState *state = regenerateTable();
  printPiecesPositions(state->list);
  printf("\n\n");

  app = gtk_application_new ("org.gtk.example", G_APPLICATION_DEFAULT_FLAGS);
  g_signal_connect (app, "activate", G_CALLBACK (activate), state);
  status = g_application_run (G_APPLICATION (app), argc, argv);
  g_object_unref (app);

  return status;
}
