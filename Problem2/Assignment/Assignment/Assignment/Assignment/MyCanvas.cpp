#include "MyCanvas.h"
#include <cmath>
#include <iostream>
#include <cstdlib>

MyCanvas::MyCanvas()
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::display()
{
    clear();

    for (int i = 0; i < 20; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            int x = 19 + j * 19;
            int y = 19 + i * 19;

            if (selected[i][j])
                drawPoint(x, y, 0, 0, 255);
            else
                drawPoint(x, y, 127, 127, 127);
        }
    }

    if (showCircle)
    {
        glLineWidth(3.0f);

        drawCircle(
            static_cast<int>(centerX),
            static_cast<int>(centerY),
            static_cast<unsigned int>(radius),
            255, 0, 0
        );

        glLineWidth(1.3f);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state,
    int x, int y)
{
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN)
        return;

    for (int i = 0; i < 20; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            int px = 19 + j * 19;
            int py = 19 + i * 19;

            double distance = std::hypot(
                double(x - px), double(y - py));

            if (distance <= 8)
            {
                selected[i][j] = !selected[i][j];
                showCircle = false;
                refresh();
                return;
            }
        }
    }
}

void MyCanvas::onMouseMotion(int, int)
{
}

void MyCanvas::resetGrid()
{
    for (int i = 0; i < 20; i++)
        for (int j = 0; j < 20; j++)
            selected[i][j] = false;

    showCircle = false;
    radius = 0;
    refresh();
}

void MyCanvas::fitCircle()
{
    showCircle = false;

    double sx = 0, sy = 0;
    int n = 0;

    for (int i = 0; i < 20; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            if (selected[i][j])
            {
                sx += 19 + j * 19;
                sy += 19 + i * 19;
                n++;
            }
        }
    }

    if (n < 3)
    {
        std::cout << "Select at least 3 points.\n";
        refresh();
        return;
    }

    double mx = sx / n;
    double my = sy / n;

    double suu = 0, svv = 0, suv = 0;
    double suz = 0, svz = 0;

    for (int i = 0; i < 20; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            if (selected[i][j])
            {
                double u = 19 + j * 19 - mx;
                double v = 19 + i * 19 - my;
                double z = u * u + v * v;

                suu += u * u;
                svv += v * v;
                suv += u * v;
                suz += u * z;
                svz += v * z;
            }
        }
    }

    double det = suu * svv - suv * suv;

    if (det <= 1e-10 * (suu + svv) * (suu + svv))
    {
        std::cout << "Invalid or collinear points.\n";
        refresh();
        return;
    }

    double a = (suz * svv - svz * suv) / (2 * det);
    double b = (svz * suu - suz * suv) / (2 * det);

    centerX = mx + a;
    centerY = my + b;

    radius = std::sqrt(
        a * a + b * b + (suu + svv) / n);

    showCircle = std::isfinite(radius) && radius > 0;

    refresh();
}

void MyCanvas::onKeyboard(unsigned char key, int, int)
{
    switch (key)
    {
    case 'g':
    case 'G':
        fitCircle();
        break;

    case 'c':
    case 'C':
        resetGrid();
        break;

    case 27:
        std::exit(0);
        break;
    }
}