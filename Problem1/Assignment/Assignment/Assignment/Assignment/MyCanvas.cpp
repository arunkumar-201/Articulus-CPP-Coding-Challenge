
#include "MyCanvas.h"
#include <iostream>
#include <cmath>
#include <cstdlib>

MyCanvas::MyCanvas()
    : isDragging(false),
    hasCircle(false),
    centerX(0),
    centerY(0),
    radius(0.0)
{
}

MyCanvas::~MyCanvas()
{
}



void MyCanvas::display()
{
    clear();

    const int gridSize = 20;

    double spacingX = static_cast<double>(_width) / (gridSize + 1);
    double spacingY = static_cast<double>(_height) / (gridSize + 1);

    double tolerance = 0.5 *
        ((spacingX < spacingY) ? spacingX : spacingY);

    double innerRadius = 0.0;
    double outerRadius = 0.0;
    bool foundPoint = false;

    for (int row = 0; row < gridSize; row++)
    {
        for (int col = 0; col < gridSize; col++)
        {
            int x = static_cast<int>((col + 1) * spacingX);
            int y = static_cast<int>((row + 1) * spacingY);

            double dx = static_cast<double>(x) - centerX;
            double dy = static_cast<double>(y) - centerY;

            double distance = std::sqrt(dx * dx + dy * dy);

            if (hasCircle && !isDragging && radius >= 1.0 &&
                std::abs(distance - radius) <= tolerance)
            {
                drawPoint(x, y, 0, 0, 255);

                if (!foundPoint)
                {
                    innerRadius = distance;
                    outerRadius = distance;
                    foundPoint = true;
                }
                else
                {
                    if (distance < innerRadius)
                        innerRadius = distance;

                    if (distance > outerRadius)
                        outerRadius = distance;
                }
            }
            else
            {
                drawPoint(x, y, 127, 127, 127);
            }
        }
    }

    if (hasCircle && radius >= 1.0)
    {
        if (isDragging)
        {
            glLineWidth(1.3f);

            drawCircle(centerX, centerY,
                static_cast<GLuint>(radius), 255, 0, 0);
        }
        else
        {
            glLineWidth(3.0f);

            drawCircle(centerX, centerY,
                static_cast<GLuint>(radius), 0, 0, 255);

            glLineWidth(1.0f);

            if (foundPoint)
            {
                drawCircle(centerX, centerY,
                    static_cast<GLuint>(std::floor(innerRadius)),
                    255, 0, 0);

                drawCircle(centerX, centerY,
                    static_cast<GLuint>(std::ceil(outerRadius)),
                    255, 0, 0);
            }
        }
    }

    glLineWidth(1.3f);

    swapBuffers();
}



void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {
        if (state == GLUT_DOWN)
        {
            centerX = x;
            centerY = y;

            radius = 0.0;
            isDragging = true;
            hasCircle = true;
        }
        else if (state == GLUT_UP && isDragging)
        {
            double dx = static_cast<double>(x) - centerX;
            double dy = static_cast<double>(y) - centerY;

            radius = std::sqrt(dx * dx + dy * dy);
            isDragging = false;
        }
    }

    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (isDragging)
    {
        double dx = static_cast<double>(x) - centerX;
        double dy = static_cast<double>(y) - centerY;

        radius = std::sqrt(dx * dx + dy * dy);

        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 27:
        std::exit(0);
        break;

    case 'c':
    case 'C':
        isDragging = false;
        hasCircle = false;
        radius = 0.0;
        break;

    default:
        break;
    }

    refresh();
}
