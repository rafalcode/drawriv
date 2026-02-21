/* graphing a sin wave using Cairo
 * remmebr that in radians the wavelenght of sin()
 * is twice pi about 6.3. In pixel terms thisis very little
 * so it has to be strethced out and this we do by divig 2*M_PI by the
 * lenght of the drawable we want. But if we want a few repeat well
 * we'll multply by the number we want.
 * the concept of frequency doesn lend to well to space
 * but the best is to view the drawable width as 1 sec and say then
 * that 3Hz would give you three wavelengths across the drawable
 */
#include<cairo/cairo.h>
#include<cmath>
#include<cstdio>

int main()
{
    const int WIDTH = 800, HEIGHT = 600;
    cairo_surface_t *surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, WIDTH, HEIGHT);
    cairo_t *cr = cairo_create(surface);

    // White background
    cairo_set_source_rgb(cr, 0, 0, 0);
    cairo_paint(cr);

    // River color and width
    cairo_set_source_rgb(cr, 0.2, 0.4, 0.8);
    cairo_set_line_width(cr, 2.5);

    // Parameters
    double startX = 50, startY = 300;
    double amplitude = 40.0;
    double totalDist = WIDTH-2*startX; // the length of our drawable
    double onehz= 2*M_PI/totalDist; // the notional 1Hz is when we cover one full wavelength in the available space
    int freq=3; // but we may want more cycles in the available space ...
    double frequency = freq*onehz;
    int nsamps = 400;

    // Total diagonal distance to travel
    printf("td=%4.4f onehz=%4.4f\n", totalDist, onehz); 

    cairo_move_to(cr, startX, startY);

    for (int i = 1; i <= nsamps; i++) {
        double t = (double)i / nsamps;
        double dist = t * totalDist;

        // Sine displacement perpendicular to diagonal
        double aval = frequency*dist; // argument (to sin) val
        double sval = sin(aval); // sinval
        double sa1 =.5*aval;
        double sa2 = 1.7*aval + 1.2;
        double sa3 = 4.*aval + .7;
        double s = amplitude*(3*sin(sa1) + 1*sin(sa2) + 4.0*sin(sa3));
        // printf("%4.4f %4.4f %4.4f %4.4f\n", dist, aval*180/M_PI, sval, s);
        
        double x = startX + dist;
        double y = startY - s;

        cairo_line_to(cr, x, y);
        // cairo_arc(cr, x, y, 2, 0, 2*M_PI);
        // cairo_fill(cr);
    }
    cairo_stroke(cr);

    cairo_surface_write_to_png(surface, "riv01.png");
    cairo_destroy(cr);
    cairo_surface_destroy(surface);
    return 0;
}
