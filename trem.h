#ifndef TREM_H
#define TREM_H

#include <QThread>
#include <QSemaphore>

class Trem : public QThread {
    Q_OBJECT
public:
    Trem(int, int, int);
    void run();

public slots:
    void setVelocidade(int);

public:
    static QSemaphore *semaphores[7];
signals:
    void updateGUI(int, int, int);

private:
    int x;
    int y;
    int ID;
    int velocidade;
    bool enable;
};

#endif // TREM_H
