#include "../include/trapezoid.h"
#include <initializer_list>
#include <cmath>
#include "../include/point.h"

Trapezoid::Trapezoid() : Figure(numOfPoints) {}

Trapezoid::Trapezoid(const std::initializer_list<Point> &t) : Figure(t) {}

Trapezoid::Trapezoid(const Trapezoid &other) : Figure(other) {}
Trapezoid::Trapezoid(Trapezoid &&other) : Figure(std::move(other)) {}

Trapezoid &Trapezoid::operator=(const Trapezoid &other) {
    Figure::operator=(other);
    return *this;
}

Trapezoid &Trapezoid::operator=(Trapezoid &&other) {
    Figure::operator=(std::move(other));
    return *this;
}

bool Trapezoid::operator==(const Trapezoid &other) const {
    return Figure::operator==(other);
}

bool Trapezoid::isValidRotationFigure() const {
    const std::vector<Point>& pts = getPoints();
    if (pts.size() != 4) return false;

    // 1. Все точки должны быть разные
    for (int i = 0; i < 4; i++) {
        for (int j = i + 1; j < 4; j++) {
            if (getPoint(i) == getPoint(j)) {
                return false;
            }
        }
    }

    // 2. Площадь должна быть положительной
    if (calcArea() <= 1e-6) {
        return false;
    }

    // 3. ОСНОВАНИЯ ДОЛЖНЫ БЫТЬ ГОРИЗОНТАЛЬНЫ
    // Проверяем нижнее основание AB
    if (fabs(getPoint(0)[1] - getPoint(1)[1]) > 1e-6) {
        return false;
    }
    
    // Проверяем верхнее основание CD (ВАЖНО! ЭТОЙ ПРОВЕРКИ НЕ БЫЛО!)
    if (fabs(getPoint(2)[1] - getPoint(3)[1]) > 1e-6) {
        return false;
    }

    // 4. БОКОВЫЕ СТОРОНЫ ДОЛЖНЫ БЫТЬ РАВНЫ (равнобедренность)
    // Для фигуры вращения это обязательно!
    double leftSide = sqrt(pow(getPoint(3)[0] - getPoint(0)[0], 2) + 
                           pow(getPoint(3)[1] - getPoint(0)[1], 2));
    double rightSide = sqrt(pow(getPoint(2)[0] - getPoint(1)[0], 2) + 
                            pow(getPoint(2)[1] - getPoint(1)[1], 2));
    
    // Строгая проверка с маленьким допуском
    if (fabs(leftSide - rightSide) > 0.001) {
        return false;
    }

    // 5. Дополнительно: проверяем симметрию
    // Для равнобедренной трапеции середины оснований на одной вертикали
    double midBottomX = (getPoint(0)[0] + getPoint(1)[0]) / 2;
    double midTopX = (getPoint(2)[0] + getPoint(3)[0]) / 2;
    
    if (fabs(midBottomX - midTopX) > 0.001) {
        return false;
    }

    // 6. Проверяем, что нижнее основание длиннее верхнего
    // (для невырожденной трапеции вращения)
    double baseAB = fabs(getPoint(1)[0] - getPoint(0)[0]);
    double baseCD = fabs(getPoint(3)[0] - getPoint(2)[0]);
    
    if (baseAB <= baseCD) {
        return false;
    }

    // 7. Проверяем высоту (должна быть положительной)
    double height = fabs(getPoint(2)[1] - getPoint(1)[1]);
    if (height < 1e-6) {
        return false;
    }

    return true;
}