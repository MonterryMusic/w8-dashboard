/* einfache XCB-Applikation, die ein Rechteck in ein Fenster zeichnet.
    Kompilierbar beispielsweise mit: gcc -o xcbtest xcbtest.c -lxcb   */

 #define KEY_LEFT   113
 #define KEY_RIGHT  114
 #define KEY_ESC    9
#define KEY_ENTER 36
#define KEY_DOWN 116
#define KEY_UP 111

 #include <xcb/xcb.h>
 #include <stdio.h>
 #include <stdlib.h>
 #include <string.h>

xcb_gcontext_t g[4];
int done = 0;
xcb_rectangle_t     r1 = { 1500, 20, 100, 100 };
xcb_rectangle_t	r2 = {1650, 20, 100, 100};
xcb_rectangle_t	r3 = {1800, 20, 100, 100};
xcb_rectangle_t r[3];
xcb_rectangle_t     r11 = { 1500, 150, 100, 100 };
xcb_rectangle_t	r12 = {1650, 150, 100, 100};
xcb_rectangle_t	r13 = {1800, 150, 100, 100};
xcb_rectangle_t rbott[3];

xcb_arc_t               a1={1680, 50, 40, 40, 0<<6, 360<<6};
xcb_point_t           tri[] = {
    {1705, 65},
    {10, 5},
    {-10, 5},
    {0, -10}
};
xcb_arc_t               a2={1485, -250, 400, 400, 315<<6, -90<<6};

/*
xcb_arc_t               a1={1200, 30, 400, 400, 45<<6, 90<<6};
xcb_arc_t               a2={1485, -250, 400, 400, 315<<6, -90<<6}; */

int active_entry = 0;
int n_entries = 3;
int active_row = 0;
 
static xcb_gc_t getFontGC (xcb_connection_t *c,
                                 xcb_screen_t     *screen,
                                 xcb_window_t      window,
                                 const char       *font_name );


static void drawText (xcb_connection_t *c, xcb_screen_t *screen, xcb_window_t window,
                           int16_t  x1, int16_t  y1,  const char *label );

static void testCookie (xcb_void_cookie_t cookie,
                xcb_connection_t *connection,
                char *errMessage ) {
        xcb_generic_error_t *error = xcb_request_check (connection, cookie);
        if (error) {
            //fprintf (stderr, "ERROR: %s : %"PRIu8"\n", errMessage , error->error_code);
            xcb_disconnect (connection);
            exit (-1);
        }
    }

    
static void updateMenu(xcb_connection_t  *c, xcb_window_t      w,  int keypress)
{
    if(keypress == KEY_DOWN || keypress == KEY_UP) //does only work for 2 rows
    {
        active_row = (active_row + 1) % 2;
    }
    else if(keypress == KEY_LEFT)
            {
                    active_entry--;
                    if(active_entry<0) active_entry = n_entries-1;
                   // xcb_poly_fill_rectangle(c, w, g[0], 1, &r2);
                   // xcb_poly_fill_rectangle(c, w, g[1], 1, &r);
                    //xcb_flush(c);
            }
    else if(keypress == KEY_RIGHT){
                active_entry++;
                if(active_entry==n_entries)active_entry=0;
                //xcb_poly_fill_rectangle(c, w, g[0], 1, &r);
                //xcb_poly_fill_rectangle(c, w, g[1], 1, &r2);
                //xcb_flush(c);
    }
    else if(keypress == KEY_ENTER){
               if(active_row == 0){
                    if(active_entry == 0)system("qjackctl -s -p=\"Unplugged\" &");
                    if(active_entry == 1)system("qjackctl -s -p=\"Steinberg\" &");
                    if(active_entry == 2)system("qjackctl -s -p=\"AH-ZED-10\" &");
                    done = 1;
                    return;
            } else if (active_row == 1) {
                    if(active_entry == 0)system("curl --silent -o /dev/null  \"http://192.168.178.20/httpapi.asp?command=setPlayerCmd:switchmode:line-in\"");
                    if(active_entry == 1)system("curl --silent -o /dev/null  \"http://192.168.178.20/httpapi.asp?command=setPlayerCmd:switchmode:bluetooth\"");
                    done = 1;
                    return;
            }
    }
    else if(keypress == KEY_ESC) {
                done = 1;
                return;
    }
    for(int i=0; i<n_entries;i++){
                if(i==active_entry && active_row == 0){
                        xcb_poly_fill_rectangle(c, w, g[0], 1, &r[i]);
                } else {
                        xcb_poly_fill_rectangle(c, w, g[1], 1,& r[i]);
                }
    }
    for(int i=0; i<n_entries; i++) {
                if(i==active_entry && active_row == 1){
                        xcb_poly_fill_rectangle(c, w, g[0], 1, &rbott[i]);
                } else {
                        xcb_poly_fill_rectangle(c, w, g[1], 1,& rbott[i]);
                }
    }
    xcb_flush(c);
}

static void drawText (xcb_connection_t  *connection, xcb_screen_t *screen, xcb_window_t      window,
               int16_t x1, int16_t y1, const char *label )
    {

        /* get graphics context */
        //xcb_gcontext_t gc = getFontGC (connection, screen, window, "fixed");
        xcb_gcontext_t gc = getFontGC (connection, screen, window, "rk16");
        

        /* draw the text */
        xcb_void_cookie_t textCookie = xcb_image_text_8_checked (connection,
                                                                 strlen (label),
                                                                 window,
                                                                 gc,
                                                                 x1, y1,
                                                                 label );

        testCookie(textCookie, connection, "can't paste text");


        /* free the gc */
        xcb_void_cookie_t gcCookie = xcb_free_gc (connection, gc);

        testCookie(gcCookie, connection, "can't free gc");
}

static xcb_gc_t getFontGC (xcb_connection_t  *connection,
               xcb_screen_t      *screen,
               xcb_window_t       window,
               const char        *font_name )
    {
        /* get font */
        xcb_font_t font = xcb_generate_id (connection);
        xcb_void_cookie_t fontCookie = xcb_open_font_checked (connection,
                                                              font,
                                                              strlen (font_name),
                                                              font_name );

        testCookie(fontCookie, connection, "can't open font");


        /* create graphics context */
        xcb_gcontext_t  gc            = xcb_generate_id (connection);
        uint32_t        mask          = XCB_GC_FOREGROUND | XCB_GC_BACKGROUND | XCB_GC_FONT;
        uint32_t        value_list[3] = { 0xffffff,
                                          0x999999,
                                          font };

        xcb_void_cookie_t gcCookie = xcb_create_gc_checked (connection,
                                                            gc,
                                                            window,
                                                            mask,
                                                            value_list );

        testCookie(gcCookie, connection, "can't create gc");


        /* close font */
        fontCookie = xcb_close_font_checked (connection, font);

        testCookie(fontCookie, connection, "can't close font");

        return gc;
    }


 int main()
 {
   xcb_connection_t    *c;
   xcb_screen_t        *s;
   xcb_window_t         w;
   xcb_gcontext_t       gs;
   xcb_gcontext_t	g2;
   xcb_generic_event_t *e;
   uint32_t             mask;
   uint32_t             values[4];
   int			active_entry = 0;

   r[0] = r1;
   r[1] = r2;
   r[2] = r3;
   
   rbott[0]=r11;
   rbott[1]=r12;
   rbott[2]=r13;
                        /* Verbindung zum X-Server öffnen */
   if((c = xcb_connect(NULL,NULL)) == NULL) {
     printf("Cannot open display\n");
     exit(1);
   }
                        /* get the first screen */
   s = xcb_setup_roots_iterator( xcb_get_setup(c) ).data;

   xcb_pixmap_t pix_test = xcb_generate_id(c);
   xcb_drawable_t drawable;
   
   xcb_void_cookie_t pix_cookie =  xcb_create_pixmap (c, 1 , pix_test, drawable, 500, 500);

   
    //style of active activeentry
   g[0] = xcb_generate_id(c);
   w = s->root;
   mask = XCB_GC_FOREGROUND | XCB_GC_GRAPHICS_EXPOSURES;
   values[0] = 0x999999;
   values[1] = 0;
   xcb_create_gc(c, g[0], w, mask, values);
    
   //style of inactive entry
    g[1] = xcb_generate_id(c);
    mask = XCB_GC_FOREGROUND | XCB_GC_GRAPHICS_EXPOSURES;
    values[0] = 0x222222;
    values[1] = 0;
    xcb_create_gc(c, g[1], w, mask, values);
        
    //style of daylight-arc
    g[2] = xcb_generate_id(c);
    mask = XCB_GC_FOREGROUND | XCB_GC_LINE_WIDTH | XCB_GC_GRAPHICS_EXPOSURES;
    values[0] = 0x000000;
    values[1] = 3;
    values[2] = 0;
    xcb_create_gc(c, g[2], w, mask, values);

    //style of text
    xcb_font_t f = xcb_generate_id (c);
    xcb_open_font (c, f, 5, "micro"); 
    
    g[3] = xcb_generate_id(c);
    mask = XCB_GC_FOREGROUND|XCB_GC_FONT | XCB_GC_GRAPHICS_EXPOSURES;
    values[0] = 0x333333;
    values[1] = f;
    values[2] = 0;
    xcb_create_gc(c, g[3], w, mask, values);
    
    
                        /* Fenster erzeugen */
   w = xcb_generate_id(c);
   
   
   mask = XCB_CW_BACK_PIXEL | XCB_CW_EVENT_MASK;
   values[0] = 0x333333;
   values[1] = XCB_EVENT_MASK_EXPOSURE | XCB_EVENT_MASK_KEY_PRESS;
   xcb_create_window(c, s->root_depth, w, s->root,
                   10, 10, 1920, 1080, 1,
                   XCB_WINDOW_CLASS_INPUT_OUTPUT, s->root_visual,
                   mask, values);

                        /* Anzeigen (einblenden, "map") des Fensters */
   xcb_map_window(c, w);

   xcb_flush(c);

                        /* event loop, Ereignisschleife */
   while (!done && (e = xcb_wait_for_event(c))) {
     switch (e->response_type & ~0x80) {
     case XCB_EXPOSE:    /* draw or redraw the window */
     {
        xcb_copy_area (c, drawable, w, g[1], 0, 0, 50, 50, 100, 100);
        xcb_poly_fill_rectangle(c, w, g[0],  1, &r[0]);
        xcb_poly_fill_rectangle(c, w, g[1], 1, &r[1]);
        xcb_poly_fill_rectangle(c, w, g[1], 1, &r[2]);
        xcb_poly_fill_rectangle(c, w, g[1],  1, &rbott[0]);
        xcb_poly_fill_rectangle(c, w, g[1], 1, &rbott[1]);
        xcb_poly_fill_rectangle(c, w, g[1], 1, &rbott[2]);
        
        //drawText(c, s, w, 1550, 80, "Unplugged");
        //xcb_image_text_8 (c, 14, w, g[3], 300,300, "this is a test");
        xcb_poly_arc(c, w, g[2], 1, &a1);
        xcb_poly_line (c, XCB_COORD_MODE_PREVIOUS, w, g[2], 4, tri);
        //xcb_poly_arc(c, w, g[2], 1, &a2);
         xcb_flush(c);
        break;
        }
        case XCB_KEY_PRESS:  /* beenden, wenn eine Taste gedrückt wird */
        {
            xcb_key_press_event_t *kp = (xcb_key_press_event_t *)e;
            //printf("%d", kp->detail);
            updateMenu(c, w, kp->detail);
            break;
            /*
            if(kp->detail == KEY_LEFT)
            {
                //printf ("Key pressed in window.");
                    xcb_poly_fill_rectangle(c, w, g[0], 1, &r2);
                    xcb_poly_fill_rectangle(c, w, g[1], 1, &r);
                    xcb_flush(c);
                    break;
            }
            if(kp->detail == KEY_RIGHT)
            {
                    xcb_poly_fill_rectangle(c, w, g[0], 1, &r);
                    xcb_poly_fill_rectangle(c, w, g[1], 1, &r2);
                    xcb_flush(c);
                    break;
            }
            if(kp->detail == KEY_ESC)
            {
                done = 1;
                break;
            }*/
        }
     }
     free(e);
   }
    
    /* Verbindung zum X-Server trennen */
   xcb_disconnect(c);

   return 0;
 }

