#pragma once
#include <QWidget>
#include <QVector>
#include <QPoint>
#include <QKeyEvent>
#include <QPaintEvent>

// определяем класс Game и наследуем его публичным способом от QWidget
class Game : public QWidget
{
protected:
    void timerEvent(QTimerEvent *e) override;

    //Обработка нажатий клавиш
    void keyPressEvent(QKeyEvent *e);

    //Рисование объектов
    void paintEvent(QPaintEvent *e) override;

    //Функция загрузки объектов
    void loadImages();

    //размещение яблока
    void locateApple();

    //движение змейки
    void move();

    //Проверка достижения границ области
    void checkCollision();

    //проверка касания головой яблока
    void checkApple();

    //Остановка игры
    void gameOver();

public:
    Game(QWidget *parent = 0);

private:
    //Зададим высоту и ширину клетки
    static const int dot_height = 10;
    static const int dot_width = 10;

    //Зададим число клеток игрового поля по высоте и ширине 
    static const int field_height = 50;
    static const int field_width = 50;

    static const int delay = 150;

    //переменная состояния, при выходе из игры устанавливается в состояние false
    bool m_inGame;

    //номер инициализированного таймера
    int m_timerId;

    //вектор,хранящий длину змейки
    QVector<QPoint> m_dots;

    //Точка хранения кооррдинаты яблока
    QPoint m_apple;

    enum Directions
    {
        left, right, up, down
    };

    //переменная, указывающая на направление движения
    Directions m_dir;

    //метод для запуска игры
    void initGame();
    

};