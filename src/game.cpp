#include "game.h"
#include <QApplication>
#include <QDebug>
#include <QPainter>
#include <QTime>
#include <QMessageBox>

Game::Game(QWidget *parent)
    : QWidget(parent)
{
    // зададим размеры окна
    resize(dot_height * field_height, dot_width * field_width);

    //
    setWindowTitle("Snake");

    initGame();
}

void Game::timerEvent(QTimerEvent *)
{
    if (m_inGame)
    {
        //проверим касается ли голова яблока
        checkApple();
        
        // вызовем функцию move
        move();

        //проверим выход за пределы поля и укусила ли змея сама себя
        checkCollision();

       
    }
    
    //переисовка области
    this->repaint();
}

// Функция для обработки ввода с клавиатуры
void Game::keyPressEvent(QKeyEvent *e)
{
    int key = e->key();

    if (key == Qt::Key_Left && m_dir != Directions::right)
    {
        m_dir = Directions::left;
    }

    if (key == Qt::Key_Right && m_dir != Directions::left)
    {
        m_dir = Directions::right;
    }

    if (key == Qt::Key_Down && m_dir != Directions::up)
    {
        m_dir = Directions::down;
    }

    if (key == Qt::Key_Up && m_dir != Directions::down)
    {
        m_dir = Directions::up;
    }
    
}

void Game::paintEvent(QPaintEvent *e)
{
    loadImages();
}

// Функция для загрузки изображений
void Game::loadImages()
{
    // создание экземпляра класса QPainter
    QPainter qp(this);

    // Отрисовка выполняется если переменная m_inGame - true
    if (m_inGame)
    {
        // Отрисуем желтое яблоко
        qp.setBrush(Qt::yellow);
        qp.drawEllipse(m_apple.x() * dot_width, m_apple.y() * dot_height, dot_width, dot_height);

        // Рисуем змейку
        for (int i = 0; i < m_dots.size(); i++)
        {
            if (i == 0)
            {
                qp.setBrush(Qt::red);
            }
            else
            {
                qp.setBrush(Qt::green);
            }
            qp.drawEllipse(m_dots[i].x() * dot_width, m_dots[i].y() * dot_height, dot_width, dot_height);
        }
    }
    else
    {
        gameOver();
    }
}

// Метод для перемещения змейки
void Game::move()
{
    for (int i = m_dots.size() - 1; i > 0; --i)
    {
        m_dots[i] = m_dots[i-1];
    }
    
    switch (m_dir)
    {
    case left:
        m_dots[0].rx() -= 1;
        break;

    case right:
        m_dots[0].rx() += 1;
        break;

    case up:
        m_dots[0].ry() -= 1;
        break;

    case down:
        m_dots[0].ry() += 1;
        break;
    }
}

//проверка столкновения с телом или границами области
void  Game::checkCollision()
{
    //проверим, укусила ли змея сама себя
    for (int i = 1; i < m_dots.size(); ++i)
    {
        //если координаты головы совпадают с координатами одного из элментов тела змеи, то игра прекращается
        if (m_dots[0] == m_dots[i])
        {
            m_inGame = false;
        }
    }

    //Проверим  выход головы за левую границу поля
    if (m_dots[0].x() < 0)  
    {
        m_inGame = false;
    }
    
    //Проверим  выход головы за верхнюю границу поля
    if (m_dots[0].y() < 0)  
    {
        m_inGame = false;
    }

    //Проверим  выход головы за правую границу поля
    if (m_dots[0].x() > field_width)  
    {
        m_inGame = false;
    }

    //Проверим  выход головы за нижнюю границу поля
    if (m_dots[0].y() > field_height)  
    {
        m_inGame = false;
    }
    
    //останов таймера при выходе за греницы и остановке игры
    if (!m_inGame)
    {
        qDebug() << m_inGame;
        killTimer(m_timerId);
    }
    
    
}

//Метод остановки игры
void Game::gameOver()
{
    QMessageBox msgb;
    msgb.setText("Game Over");
    msgb.exec();

    initGame();
}

/*Метод для размещения яблока. Используем метод qrand для случайногго задания координаты яблока
по кооррдинатам х и у */
void Game::locateApple()
{
    QTime time = QTime::currentTime();
    qsrand((uint)time.msec());
    m_apple.rx() = qrand() % dot_width;
    m_apple.ry() = qrand() % dot_height;
}

void Game::checkApple()
{
    if (m_apple == m_dots[0])
    {
        m_dots.push_back(QPoint(0,0));
        locateApple();
    }
    
}

void Game::initGame()
{
    // Инициация игры. переменная принимает значение true в течение игры
    m_inGame = true;

    // Начальное направление перемещения змейки
    m_dir = right;

    // начальное число звеньев змейки (3)
    m_dots.resize(3);

    // Зададим начальное положение змейки
    for (int i = 0; i < m_dots.size(); ++i)
    {
        m_dots[i].rx() = m_dots.size() - i - 1;
        m_dots[i].ry() = 0;
    }

    // Вызов метода расположения яблока на игровом поле
    locateApple();

    //Запуск таймера
    m_timerId = startTimer(delay);
}