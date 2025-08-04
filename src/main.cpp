#include "game.h"
#include <QApplication>


int main(int argc, char *argv[])
{
    //создаем экземпляр класса Qapplication и называем его app
    QApplication app(argc, argv);
    
    //создаем экземпляр класса Game
    Game game;

    game.show();

    return app.exec();
}