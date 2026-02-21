#include <cairo/cairo.h>
#include <cmath>
#include <cstdio>

int main() {
    const int WIDTH = 800, HEIGHT = 800;
    cairo_surface_t *surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, WIDTH, HEIGHT);
    cairo_t *cr = cairo_create(surface);

    // White background
    cairo_set_source_rgb(cr, 0, 0, 0);
    cairo_paint(cr);

    // River color and width
    cairo_set_source_rgb(cr, 0.2, 0.4, 0.8);
    cairo_set_line_width(cr, 2.5);

    // Diagonal direction vector (normalized)
    double dx = 1.0, dy = 1.0;
    double len = sqrt(dx*dx + dy*dy);
    dx /= len; dy /= len;

    // Perpendicular vector (rotated 90 degrees)
    double px = -dy, py = dx;

    // Parameters
    double amplitude = 40.0;
    double frequency = 0.1;
    int steps = 50;

    // Start near top-left
    double startX = 50, startY = 50;
    // Total diagonal distance to travel
    double totalDist = (WIDTH - 100) * sqrt(2.0);

    cairo_move_to(cr, startX, startY);

    for (int i = 1; i <= steps; i++) {
        double t = (double)i / steps;
        double dist = t * totalDist;

        // Position along the diagonal
        double bx = startX + dist * dx;
        double by = startY + dist * dy;

        // Sine displacement perpendicular to diagonal
        double aval = frequency*dist; // argument (to sin) val
        double sval = sin(aval); // sinval
        double s = amplitude*sin(frequency * dist);
        printf("%4.4f %4.4f %4.4f %4.4f\n", dist, aval*180/M_PI, sval, s);
        
        double x = bx + s * px;
        double y = by + s * py;

        cairo_line_to(cr, x, y);
    }

    cairo_stroke(cr);

    cairo_surface_write_to_png(surface, "riv0.png");
    cairo_destroy(cr);
    cairo_surface_destroy(surface);
    return 0;
}
