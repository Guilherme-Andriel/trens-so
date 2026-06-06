#include "trem.h"
#include <QtCore>

// Inicialização dos 7 semáforos compartilhados (todos começam livres com valor 1)
QSemaphore *Trem::semaphores[7] = {
    new QSemaphore(1), new QSemaphore(1), new QSemaphore(1),
    new QSemaphore(1), new QSemaphore(1), new QSemaphore(1),
    new QSemaphore(1)
};

Trem::Trem(int ID, int x, int y){
    this->ID = ID;
    this->x = x;
    this->y = y;
    this->velocidade = 100;
    this->enable = true;
}

void Trem::setVelocidade(int valorSlider){
    this->velocidade = 210 - valorSlider;
    if(this->velocidade < 10) this->velocidade = 10;
}

void Trem::run(){
    while(enable){
        if(velocidade == 0){
            msleep(100);
            continue;
        }

        switch (ID){
        case 1:
            // Reta Superior (indo para a direita)
            if (y == 30 && x < 330) {
                x += 10;
            }
            // Reta Direita (descendo) - Divisa vertical com Trem 2 e encontra Trem 4 embaixo
            else if (x == 330 && y < 230) {
                // SENSOR DE ENTRADA: Vai entrar na área crítica (330, 140)
                if (y == 110) {
                    semaphores[2]->acquire(); // Tranca o canal vertical com Trem 2
                    semaphores[0]->acquire(); // Tranca o canal de baixo com Trem 4
                }
                y += 10;
            }
            // Reta Inferior (indo para a esquerda) - Compartilhada com Trem 4
            else if (y == 230 && x > 60) {
                // SENSOR DE SAÍDA: Saiu da reta vertical com o Trem 2
                if (x == 300) {
                    semaphores[2]->release();
                }
                x -= 10;
            }
            // Reta Esquerda (subindo)
            else if (x == 60 && y > 30) {
                // SENSOR DE SAÍDA: Passou do ponto crítico (190, 230) e limpou a área do Trem 4
                if (y == 200) {
                    semaphores[0]->release();
                }
                y -= 10;
            }
            break;

         case 2:
            // Reta Superior (indo para a direita)
            if (y == 30 && x < 600) {
                x += 10;
            }
            // Reta Direita (descendo) - Divisa com Trem 3 e Trem 5
            else if (x == 600 && y < 330) {
                // SENSOR DE ENTRADA: Vai entrar no cruzamento com Trem 3 (600, 140)
                if (y == 110) {
                    semaphores[1]->acquire();
                }
                // SENSOR DE ENTRADA: Vai entrar no cruzamento horizontal com Trem 5 (600, 280)
                if (y == 300) {
                    semaphores[3]->acquire();
                }
                y += 10;
            }
            // Reta Inferior (indo para a esquerda) - Compartilhada horizontalmente com Trem 5 em y=330
            else if (y == 330 && x > 330) {
                // SENSOR DE SAÍDA: Limpou a reta vertical com o Trem 3
                if (x == 570) {
                    semaphores[1]->release();
                }
                x -= 10;
            }
            // Reta Esquerda (subindo) - Compartilhada verticalmente com Trem 1 em x=330
            else if (x == 330 && y > 30) {
                // SENSOR DE SAÍDA: Limpou a reta de baixo compartilhada com o Trem 5
                if (y == 300) {
                    semaphores[3]->release();
                }
                // SENSOR DE ENTRADA: Antes de passar pelo ponto crítico (330, 140) subindo
                if (y == 170) {
                    semaphores[2]->acquire(); // Pede o trilho vertical contra o Trem 1
                }
                // SENSOR DE SAÍDA: Subiu e liberou o Trem 1
                if (y == 110) {
                    semaphores[2]->release();
                }
                y -= 10;
            }
            break;

         case 3:
            // Reta Superior (indo para a direita)
            if (y == 30 && x < 870) {
                x += 10;
            }
            // Reta Direita (descendo)
            else if (x == 870 && y < 230) {
                y += 10;
            }
            // Reta Inferior (indo para a esquerda) - Encontra o Trem 6 em (740, 230)
            else if (y == 230 && x > 600) {
                // SENSOR DE ENTRADA: Vai passar pela junção com Trem 6
                if (x == 770) {
                    semaphores[4]->acquire();
                }
                x -= 10;
            }
            // Reta Esquerda (subindo) - Compartilhada com Trem 2 em x=600
            else if (x == 600 && y > 30) {
                // SENSOR DE SAÍDA: Limpou a curva de baixo com o Trem 6
                if (y == 200) {
                    semaphores[4]->release();
                }
                // SENSOR DE ENTRADA: Vai invadir a descida do Trem 2
                if (y == 170) {
                    semaphores[1]->acquire();
                }
                // SENSOR DE SAÍDA: Subiu e limpou a reta vertical do Trem 2
                if (y == 110) {
                    semaphores[1]->release();
                }
                y -= 10;
            }
            break;

         case 4:
            // Reta Superior (indo para a direita) - Compartilhada horizontalmente com Trem 1 em y=230
            if (y == 230 && x < 330) {
                // SENSOR DE ENTRADA: Vai passar pelo ponto crítico (190, 230)
                if (x == 160) {
                    semaphores[0]->acquire();
                }
                x += 10;
            }
            // Reta Direita (descendo) - Compartilhada verticalmente com Trem 5 em x=330
            else if (x == 330 && y < 430) {
                // SENSOR DE SAÍDA: Passou a reta superior e liberou o Trem 1
                if (y == 250) {
                    semaphores[0]->release();
                }
                // SENSOR DE ENTRADA: Vai passar pelas colisões com o Trem 5 (330, 280 / 380)
                if (y == 260) {
                    semaphores[5]->acquire();
                }
                y += 10;
            }
            // Reta Inferior (indo para a esquerda)
            else if (y == 430 && x > 60) {
                // SENSOR DE SAÍDA: Limpou o trilho vertical do Trem 5
                if (x == 300) {
                    semaphores[5]->release();
                }
                x -= 10;
            }
            // Reta Esquerda (subindo)
            else if (x == 60 && y > 230) {
                y -= 10;
            }
            break;

         case 5:
            // Reta Superior (indo para a direita) - Compartilhada horizontalmente com Trem 2 em y=330
            if (y == 330 && x < 600) {
                // SENSOR DE ENTRADA: Vai cruzar no ponto (470, 330)
                if (x == 440) {
                    semaphores[3]->acquire();
                }
                x += 10;
            }
            // Reta Direita (descendo) - Compartilhada verticalmente com Trem 6 em x=600
            else if (x == 600 && y < 430) {
                // SENSOR DE SAÍDA: Limpou a reta horizontal de cima com o Trem 2
                if (y == 350) {
                    semaphores[3]->release();
                }
                // SENSOR DE ENTRADA: Vai descer rumo ao ponto crítico (600, 380) com Trem 6
                if (y == 360) {
                    semaphores[6]->acquire();
                }
                y += 10;
            }
            // Reta Inferior (indo para a esquerda)
            else if (y == 430 && x > 330) {
                // SENSOR DE SAÍDA: Fez a curva e liberou a descida do Trem 6
                if (x == 570) {
                    semaphores[6]->release();
                }
                x -= 10;
            }
            // Reta Esquerda (subindo) - Compartilhada verticalmente com Trem 4 em x=330
            else if (x == 330 && y > 330) {
                // SENSOR DE ENTRADA: Vai subir no trilho crítico do Trem 4
                if (y == 400) {
                    semaphores[5]->acquire();
                }
                y -= 10;
            }
            break;

        case 6:
            // Reta Superior (indo para a direita) - Compartilhada horizontalmente com Trem 3 em y=230
            if (y == 230 && x < 870) {
                // SENSOR DE ENTRADA: Vai passar pelo ponto crítico (740, 230) com o Trem 3
                if (x == 710) {
                    semaphores[4]->acquire();
                }
                x += 10;
            }
            // Reta Direita (descendo)
            else if (x == 870 && y < 430) {
                // SENSOR DE SAÍDA: Limpou a reta de cima compartilhada com o Trem 3
                if (y == 250) {
                    semaphores[4]->release();
                }
                y += 10;
            }
            // Reta Inferior (indo para a esquerda)
            else if (y == 430 && x > 600) {
                x -= 10;
            }
            // Reta Esquerda (subindo) - Compartilhada verticalmente com Trem 5 em x=600
            else if (x == 600 && y > 230) {
                // SENSOR DE ENTRADA: Vai subir invadindo o espaço do Trem 5 perto de (600, 380)
                if (y == 400) {
                    semaphores[6]->acquire();
                }
                // SENSOR DE SAÍDA: Subiu e limpou a reta vertical do Trem 5
                if (y == 300) {
                    semaphores[6]->release();
                }
                y -= 10;
            }
            break;

        default:
            break;
        }

        emit updateGUI(ID, x, y);
        msleep(velocidade);
    }
}
