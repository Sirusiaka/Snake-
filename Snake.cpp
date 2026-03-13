#include <ncurses.h>
#include <vector>
#include <random>
#include <thread>
#include <chrono>

using namespace std;

unsigned seed = chrono::system_clock::now().time_since_epoch().count();
mt19937 engine(seed);


enum wasd {
    w = 'w',
    a = 'a',
    s = 's',
    d = 'd',
    e = 'e',
    q = 'q',
    c = 'c',
    x = 'x'
};

struct snake {
    int x;
    int y;
};

vector<snake> snakes;
vector<snake> old = snakes;
vector<snake> apple;



int dx = 0, dy = 0;
int maxX, maxY;
int appleAmmount = 100;

bool tf = 1;

void information(int rX, int rY, int maxElements){
    move(2, 2); clrtoeol();
    mvprintw(2, 2, "%i %i", snakes[maxElements - 1].x, snakes[maxElements - 1].y); /*Голова*/
        
    move(4, 2); clrtoeol();
    mvprintw(4, 2, "%i %i", snakes[0].x, snakes[0].y); /*Хвіст*/

    move(6, 2); clrtoeol();
    mvprintw(6, 2, "%i %i", dy, dx); /*Кординати руху*/

    move(8, 2); clrtoeol();
    mvprintw(8, 2, "%i %i", rY, rX); /*Кординати руху*/

}

int movement(char l){

    switch (l)
    {
    case w:
        return dx = 0, dy = -1;
    case a:
        return dx = -1, dy = 0;
    case s:
        return dx = 0, dy = 1;
    case d:
        return dx = 1, dy = 0;
    case e:
        return dx = 1, dy = 1;
    case q:
        return dx = -1, dy = 1;
    case c:
        return tf = 1;
    case x:
        return 0;
    }
    return 0;
}



int main(){
    initscr();
    start_color();
    cbreak();     
    noecho();
    curs_set(0);
    getmaxyx(stdscr, maxY, maxX);

    std::uniform_int_distribution<int> randomX(0, maxX);
    std::uniform_int_distribution<int> randomY(0, maxY);
    
    snakes.push_back({20, 20});
    snakes.push_back({21, 20});
    snakes.push_back({22, 20});
    snakes.push_back({23, 20});
    snakes.push_back({24, 20});
    snakes.push_back({25, 20});
    


    while (tf)
    {
        init_pair(1, COLOR_BLACK, COLOR_RED); 
        init_pair(2, COLOR_BLACK, COLOR_GREEN);

        int rX = randomX(engine);
        int rY = randomY(engine);    

        if(appleAmmount > 0){
            apple.push_back({rX, rY});
            appleAmmount--;
        }
        

        char key = getch();
        
        clear(); /*Кожен рух очищує все поле */
        
        old = snakes;

        size_t maxElements = snakes.size();
        size_t maxElementsApple = apple.size();

        nodelay(stdscr, 1);
        
        movement(key);

        information(rX, rY, maxElements);

        snakes[maxElements - 1].x += dx; /*Головка Х*/
        snakes[maxElements - 1].y += dy; /*Головка У*/

        for(size_t d = 0; d < maxElements - 1; d++){
            snakes[d] = old[d + 1];
            if(snakes[maxElements - 1].x == snakes[d].x && snakes[maxElements - 1].y == snakes[d].y){
                clear();
                d = maxElements - 1;
                mvprintw(8, maxX / 2, "Game over!");
                nodelay(stdscr, 0);
            };
        } /*Переведеня Тіла та Хвоста до Голови*/

        for(size_t i = 0; i <= maxElementsApple - 1; i++){
            attron(COLOR_PAIR(1));
            mvaddch(apple[i].y, apple[i].x, '@');

            if(snakes[maxElements - 1].x == apple[i].x && snakes[maxElements - 1].y == apple[i].y){
                mvaddch(apple[i].y, apple[i].x,' ');
                apple[i].y = rY, apple[i].x = rX;
                snakes.push_back({snakes[maxElements - 1].x, snakes[maxElements - 1].y});       
            } /*Яблуко*/
        }

        for(size_t i = 0; i <= maxElements - 1; i++){
            attron(COLOR_PAIR(2));
            mvaddch(snakes[i].y, snakes[i].x, 'x');
            /*Малюємо змійку*/
            refresh();
        }

        this_thread::sleep_for(100ms);
    }
    
}

