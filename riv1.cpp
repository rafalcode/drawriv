#include <cairo/cairo.h>
#include <cmath>
#include <cstdio>

int main() {
    const int WIDTH = 800, HEIGHT = 800;
    cairo_surface_t *surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, WIDTH, HEIGHT);
    cairo_t *cr = cairo_create(surface);

    // White background
    cairo_set_source_rgb(cr, 1, 1, 1);
    cairo_paint(cr);

    // River color and width
    cairo_set_source_rgb(cr, 0.2, 0.4, 0.8);
    cairo_set_line_width(cr, 2.5);

    // Diagonal direction vector (normalized)00
    double angleDeg = 25.0;
    double angleRad = angleDeg * M_PI / 180.0;

    double dx = cos(angleRad);
    double dy = sin(angleRad);

    double len = sqrt(dx*dx + dy*dy);
    dx /= len; dy /= len;

    // Perpendicular vector (rotated 90 degrees)
    double px = -dy, py = dx;

    // Parameters
    double amplitude = 40.0;
    double frequency = 0.05;
    int steps = 50;

    // Start near top-left
    double startX = 50, startY = 50;
    // Total diagonal distance to travel
    double totalDist = (WIDTH - 100) * sqrt(2.0);

    cairo_move_to(cr, startX, startY);

    for (int i = 1; i <= steps; i++) {
        double t = (double)i / steps;
        double dist = t * totalDist*5;

        // Position along the slanting line
        double bx = startX + dist * dx;
        double by = startY + dist * dy;

        // Sine displacement perpendicular to diagonal
        // double s = amplitude * sin(frequency * dist);
        double sa1 =.5*dist;
        double sa2 = 1.7*dist + 1.2;
        double sa3 = 4.*dist + .7;
        double s = 3*sin(sa1) + 1*sin(sa2) + 4.0*sin(sa3);
        printf("sa1=%4.4f sa2=%4.4f sa3=%4.4f\n", sa1, sa2, sa3);

        double x = bx + s * px;
        double y = by + s * py;
        cairo_line_to(cr, x, y);
    }

    cairo_stroke(cr);

    cairo_surface_write_to_png(surface, "riv1.png");
    cairo_destroy(cr);
    cairo_surface_destroy(surface);
    return 0;
}
