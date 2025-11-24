/*
 * Copyright © 2015 Uli Schlachter <psychon@znc.in>
 *
 * Permission to use, copy, modify, distribute, and sell this software and its
 * documentation for any purpose is hereby granted without fee, provided that
 * the above copyright notice appear in all copies and that both that copyright
 * notice and this permission notice appear in supporting documentation, and
 * that the name of the copyright holders not be used in advertising or
 * publicity pertaining to distribution of the software without specific,
 * written prior permission.  The copyright holders make no representations
 * about the suitability of this software for any purpose.  It is provided "as
 * is" without express or implied warranty.
 *
 * THE COPYRIGHT HOLDERS DISCLAIM ALL WARRANTIES WITH REGARD TO THIS SOFTWARE,
 * INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS, IN NO
 * EVENT SHALL THE COPYRIGHT HOLDERS BE LIABLE FOR ANY SPECIAL, INDIRECT OR
 * CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE,
 * DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER
 * TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE
 * OF THIS SOFTWARE.
 *
 * find_visual() is adapted from draw_find_visual() from the Awesome
 * window manager (http://awesome.naquadah.org).
 */

#define KEY_LEFT   113
#define KEY_RIGHT  114
#define KEY_ESC    9
#define KEY_ENTER 36
#define KEY_DOWN 116
#define KEY_UP 111

#define M_PI 3.141


#include <xcb/xcb.h>
#include <cairo-xcb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#include <time.h>


int done = 0;
int active_entry = 0;
int active_row = 0;
int n_entries = 3;

cairo_rectangle_t     r0 = { 1500, 20, 100, 100 };
cairo_rectangle_t	r1 = {1650, 20, 100, 100};
cairo_rectangle_t	r2 = {1800, 20, 100, 100};
cairo_rectangle_t r[3];
cairo_rectangle_t     r11 = { 1500, 150, 100, 100 };
cairo_rectangle_t	r12 = {1650, 150, 100, 100};
cairo_rectangle_t	r13 = {1800, 150, 100, 100};
cairo_rectangle_t rbott[3];

cairo_surface_t *overlay;


static xcb_visualtype_t *find_visual(xcb_connection_t *c, xcb_visualid_t visual)
{
    xcb_screen_iterator_t screen_iter = xcb_setup_roots_iterator(xcb_get_setup(c));

    for (; screen_iter.rem; xcb_screen_next(&screen_iter)) {
        xcb_depth_iterator_t depth_iter = xcb_screen_allowed_depths_iterator(screen_iter.data);
        for (; depth_iter.rem; xcb_depth_next(&depth_iter)) {
            xcb_visualtype_iterator_t visual_iter = xcb_depth_visuals_iterator(depth_iter.data);
            for (; visual_iter.rem; xcb_visualtype_next(&visual_iter))
                if (visual == visual_iter.data->visual_id)
                    return visual_iter.data;
        }
    }

    return NULL;
}

static void paintRectangle(cairo_t *cr, cairo_rectangle_t r, double gamma){
        cairo_rectangle(cr, r.x, r.y, r.width, r.height);
        cairo_set_source_rgb(cr,gamma, gamma, gamma);
        cairo_stroke_preserve(cr);
        cairo_fill(cr);
}


static void updateMenu(cairo_t *cr, int keypress){
    
    if(keypress == KEY_DOWN || keypress == KEY_UP) //does only work for 2 rows
    {
        active_row = (active_row + 1) % 2;
    }
    if(keypress == KEY_ESC) {
                done = 1;
                return;
    }
    else if(keypress == KEY_RIGHT) {
                active_entry++;
                if(active_entry == n_entries)active_entry = 0;
    }
    else if(keypress == KEY_LEFT) {
                    active_entry--;
                    if(active_entry<0) active_entry = n_entries-1;
    }
    else if(keypress == KEY_ENTER){
               if(active_row == 0){
                        if(active_entry == 0)system("qjackctl -s -p=\"Unplugged\" &");
                        if(active_entry == 1)system("qjackctl -s -p=\"Steinberg\" &");
                        if(active_entry == 2)system("qjackctl -s -p=\"AH-ZED-10\" &");
                        done = 1;
                        return;
                } else if (active_row == 1) {
                    printf("hi\n");
                    if(active_entry == 0)system("curl --silent -o /dev/null  \"http://192.168.178.42/httpapi.asp?command=setPlayerCmd:switchmode:line-in\"");
                    if(active_entry == 1)system("curl --silent -o /dev/null  \"http://192.168.178.42/httpapi.asp?command=setPlayerCmd:switchmode:bluetooth\"");
                    done = 1;
                    return;
            }
                
    }
    for(int i=0; i<n_entries; i++) {
            if(i == active_entry && active_row == 0) {
                    paintRectangle(cr, r[i], 0.45);
            } else {
                    paintRectangle(cr, r[i], 0.15);
            }
    }
    for(int i=0; i<n_entries; i++) {
                if(i==active_entry && active_row == 1){
                        paintRectangle(cr, rbott[i], 0.45);
                } else {
                        paintRectangle(cr, rbott[i], 0.15);
                }
    }
    cairo_set_source_surface (cr, overlay, 0, 0);
    cairo_paint (cr);
}


static void do_clock_drawing(cairo_t *cr)
{
    cairo_set_source_rgb(cr, 0.45, 0.45, 0.45);
    time_t now = time(0);
    struct tm * time= localtime(&now);
    
    int hour = time->tm_hour;
    int minute = time->tm_min;
    
    cairo_select_font_face(cr, "Serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(cr, 230);
    cairo_glyph_t glyph[5];
    glyph[0] = (cairo_glyph_t) {hour / 10 + 19, 35, 200};
    glyph[1] = (cairo_glyph_t) {hour % 10 + 19, 145, 200};
    glyph[2] = (cairo_glyph_t) {29, 270, 200};
    glyph[3] = (cairo_glyph_t) {minute/10+19, 325, 200};
    glyph[4] = (cairo_glyph_t) {minute%10+19, 435, 200};
    cairo_show_glyphs(cr, glyph, 5);
}


static void do_forecast_drawing(cairo_t *cr)
{
    cairo_set_source_rgb(cr, 0.45, 0.45, 0.45);
    FILE *fptr = fopen("/home/jan/.bin/w8-screen/forecast", "r");
    char vals[6][3];
    cairo_rectangle_t	bars[6];
    for(int i=0; i < 6; i++){
        fgets(vals[i], 6, fptr);
        int height = (vals[i][0] - 48) * 10;
        if(height != 0) {
            cairo_rectangle_t temp = {50 + i * 95, 400-height, 10, height};
            bars[i] = temp;
            paintRectangle(cr, bars[i], 0.45);
        }
    }
    fclose(fptr);
    //cairo_rectangle_t	bars[6] = {50, 400, 10, 100};
}


static void do_sun_drawing(cairo_t *cr)
{
    cairo_set_source_rgb(cr, 0.45, 0.45, 0.45);
    FILE *fptr = fopen("/home/jan/.bin/w8-screen/sun", "r");
    char sunrise[6];
    char sunset[6];
    fgets(sunrise, 6, fptr);
    fgets(sunset, 6, fptr);
    fgets(sunset, 6, fptr);
    fclose(fptr);
    
    cairo_select_font_face(cr, "Serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(cr, 40);
    cairo_move_to(cr, 40, 296);
    cairo_line_to(cr, 45, 306);
    cairo_line_to(cr, 35, 306);
    cairo_close_path(cr);
    
    cairo_move_to(cr, 180, 306);
    cairo_line_to(cr, 185, 296);
    cairo_line_to(cr, 175, 296);
    
    cairo_move_to(cr, 50, 308);
    cairo_show_text(cr, sunrise);
    cairo_move_to(cr, 190, 308);
    cairo_show_text(cr, sunset);
}


static void do_weather_drawing(cairo_t *cr)
{
    cairo_set_source_rgb(cr, 0.45, 0.45, 0.45);
    FILE *fptr = fopen("/home/jan/.bin/w8-screen/temp", "r");
    float dtemp = 0;
    char descr[20];
    fscanf(fptr, "%f", &dtemp);
    //fscanf(fptr, "%s", &descr[0]);
    fgets(descr, 20, fptr);
    fgets(descr, 20, fptr);
    fclose(fptr);
    
    int i = strlen(descr);
    //printf("%d\n", i);
    descr[i-1] = '\0'; 
    
    int temp = (int) dtemp;
    
    cairo_select_font_face(cr, "Serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(cr, 40);
    cairo_move_to(cr, 295 - i * 20, 240);
    cairo_show_text(cr, descr);
    cairo_set_font_size(cr, 130);
    cairo_glyph_t glyph[4];
    glyph[0] = (cairo_glyph_t) {temp/10+19, 300, 310};
    glyph[1] = (cairo_glyph_t) {temp%10+19, 365, 310};
    glyph[2] = (cairo_glyph_t) {114, 436, 310};
    glyph[3] = (cairo_glyph_t) {38, 475, 310};
    cairo_show_glyphs(cr, glyph, 4);
}


int main()
{
    xcb_connection_t *c;
    xcb_screen_t *screen;
    xcb_window_t window;
    xcb_visualtype_t *visual;
    xcb_generic_event_t *e;
    cairo_surface_t *surface;
    uint32_t             mask;
    uint32_t             values[4];
    cairo_t *cr;
    
    r[0] = r0;
   r[1] = r1;
   r[2] = r2;
    
   rbott[0]=r11;
   rbott[1]=r12;
   rbott[2]=r13;
    
    c = xcb_connect(NULL, NULL);
    if (xcb_connection_has_error(c)) {
        fprintf(stderr, "Could not connect to X11 server");
        return 1;
    }

    mask = XCB_CW_BACK_PIXEL | XCB_CW_EVENT_MASK;
    values[0] = 0x333333;
    values[1] = XCB_EVENT_MASK_EXPOSURE | XCB_EVENT_MASK_KEY_PRESS;
    screen = xcb_setup_roots_iterator(xcb_get_setup(c)).data;
    window = xcb_generate_id(c);
    xcb_create_window(c, XCB_COPY_FROM_PARENT, window, screen->root,
            20, 20, 1920, 1080, 1,
            XCB_WINDOW_CLASS_INPUT_OUTPUT,
            screen->root_visual,
            mask,
            values);
    xcb_map_window(c, window);

    visual = find_visual(c, screen->root_visual);
    if (visual == NULL) {
        fprintf(stderr, "Some weird internal error...?!");
        xcb_disconnect(c);
        return 1;
    }
    surface = cairo_xcb_surface_create(c, window, visual, 1920, 1080);
    cr = cairo_create(surface);

    xcb_flush(c);
    
    while (!done && (e = xcb_wait_for_event(c))) {
     switch (e->response_type & ~0x80) {
     case XCB_EXPOSE:    /* draw or redraw the window */
     {
        // printf("exposing myself.\n");
        
         /* Avoid extra redraws by checking if this is
             * the last expose event in the sequence
             */
            if (((xcb_expose_event_t *) e)->count != 0)
                break;

            //cairo_set_source_rgb(cr, 0.2, 0.2, 0.2);
            //cairo_paint(cr);

            //cairo_curve_to(cr, 80, 250, 160, 220, 240, 250);
            //cairo_curve_to(cr, 240, 250, 320, 280, 400, 250);
            
            paintRectangle(cr, r0, 0.45);
            paintRectangle(cr, r1, 0.15);
            paintRectangle(cr, r2, 0.15);
            paintRectangle(cr, r11, 0.15);
            paintRectangle(cr, r12, 0.15);
            paintRectangle(cr, r13, 0.15);
            
            do_clock_drawing(cr);
            do_weather_drawing(cr);
            do_sun_drawing(cr);
            do_forecast_drawing(cr);
            cairo_stroke_preserve(cr);
            
            //cairo_arc(cr, 120, 350, 80, 225 * (M_PI / 180), -45 * (M_PI /  180));
            //cairo_curve_to(cr, 80, 250, 160, 220, 240, 250);
            //cairo_stroke_preserve(cr);
            
            overlay = cairo_image_surface_create_from_png ("/home/jan/.bin/w8-screen/overlay.png");
            //cairo_translate(cr, 150, 20);
            cairo_set_source_surface (cr,overlay, 0, 0);
            cairo_paint (cr);
            
            /*
            cairo_rectangle(cr, 1500, 20, 100, 100);
            cairo_set_source_rgba(cr, 0.5, 0.5, 0.5, 1);
            cairo_fill(cr);
            cairo_rectangle(cr, 1650, 20, 100, 100);
            cairo_rectangle(cr, 1800, 20, 100, 100);
            cairo_set_source_rgba(cr, 0.2, 0.2, 0.2, 1);
            cairo_fill(cr);
            */
            cairo_surface_flush(surface);
            break;
        }
        case XCB_KEY_PRESS:  /* beenden, wenn eine Taste gedrückt wird */
        {
            xcb_key_press_event_t *kp = (xcb_key_press_event_t *)e;
            //printf("%d", kp->detail);
            updateMenu(cr, kp->detail);
            break;
        }
     }
     free(e);
     xcb_flush(c);
   }
    
    cairo_surface_finish(surface);
    cairo_surface_destroy(surface);
    cairo_surface_destroy(overlay);
    xcb_disconnect(c);
    return 0;
}
