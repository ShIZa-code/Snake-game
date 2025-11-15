#include <graphics.h>
#include <conio.h>
#include <stdlib.h>
#include <time.h>
#include <fstream>

#define UP 72
#define DOWN 80
#define LEFT 75
#define RIGHT 77

struct Point { int x, y; };
int bestScore = 0;

void loadBestScore() {
    std::ifstream file("bestscore.txt");
    if(file.is_open()){ file >> bestScore; file.close(); }
    else bestScore = 0;
}

void saveBestScore() {
    std::ofstream file("bestscore.txt");
    if(file.is_open()){ file << bestScore; file.close(); }
}

void drawSnake(Point snake[], int len, int size){
    for(int i=0;i<len;i++){
        if(i==0){
            setfillstyle(SOLID_FILL,GREEN);
            fillellipse(snake[i].x+size/2,snake[i].y+size/2,size/2,size/2);
            setcolor(WHITE);
            fillellipse(snake[i].x+size/3,snake[i].y+size/3,2,2);
            fillellipse(snake[i].x+size/1.5,snake[i].y+size/3,2,2);
        } else{
            setfillstyle(SOLID_FILL,LIGHTGREEN);
            fillellipse(snake[i].x+size/2,snake[i].y+size/2,size/2-1,size/2-1);
        }
    }
}

void showMenu(int w,int h){
    cleardevice();
    setcolor(WHITE);
    settextstyle(3,0,5);
    outtextxy(w/2-170,h/2-150,(char*)"SNAKE GAME");
    settextstyle(3,0,3);
    outtextxy(w/2-180,h/2-30,(char*)"1. Play Game");
    outtextxy(w/2-180,h/2+30,(char*)"2. How to Play");
    outtextxy(w/2-180,h/2+90,(char*)"3. Exit");
    outtextxy(w/2-180,h/2+170,(char*)"Enter choice:");
}

void showInstructions(int w,int h){
    cleardevice();
    setcolor(YELLOW);
    settextstyle(3,0,4);
    outtextxy(w/2-180,100,(char*)"HOW TO PLAY");
    settextstyle(3,0,2);
    outtextxy(150,220,(char*)"-> Use ARROW KEYS to move the snake");
    outtextxy(150,260,(char*)"-> Eat RED food to grow and score points");
    outtextxy(150,300,(char*)"-> Avoid hitting walls or yourself");
    outtextxy(150,340,(char*)"-> Each food = +10 points");
    outtextxy(150,380,(char*)"-> Game ends if you hit wall or body");
    outtextxy(150,420,(char*)"-> Press any key to return to menu");
    getch();
}

int playGame(int w,int h){
	int speed = 120;  
    srand(time(0));
    int blockSize=20;
    Point snake[300];
    int snakeLen=5;
    int dir=RIGHT;
    int score=0;
    bool gameOver=false;

    for(int i=0;i<snakeLen;i++){
        snake[i].x=200-i*blockSize;
        snake[i].y=200;
    }

    Point food;
    food.x=(rand()%(w/blockSize))*blockSize;
    food.y=(rand()%(h/blockSize))*blockSize;

    int activePage=0, visualPage=1;

    while(!gameOver){
        setactivepage(activePage);  // Draw off-screen
        cleardevice();

        // Background
        setfillstyle(SOLID_FILL, BLACK);
        bar(0,0,w,h);

        // Draw food
        setfillstyle(SOLID_FILL,RED);
        fillellipse(food.x+blockSize/2,food.y+blockSize/2,10,10);

        // Move snake body
        for(int i=snakeLen-1;i>0;i--) snake[i]=snake[i-1];

        // Handle input
        if(kbhit()){
            char ch=getch();
            if(ch==0) ch=getch(); // arrow keys
            if(ch==UP && dir!=DOWN) dir=UP;
            if(ch==DOWN && dir!=UP) dir=DOWN;
            if(ch==LEFT && dir!=RIGHT) dir=LEFT;
            if(ch==RIGHT && dir!=LEFT) dir=RIGHT;
        }

        // Move head
        if(dir==RIGHT) snake[0].x+=blockSize;
        if(dir==LEFT) snake[0].x-=blockSize;
        if(dir==UP) snake[0].y-=blockSize;
        if(dir==DOWN) snake[0].y+=blockSize;

        // Eat food
        if(snake[0].x==food.x && snake[0].y==food.y){
        snakeLen++;
        score += 10;
        // Make the snake slightly faster each time it eats
        if(speed > 40)   // prevent too much speed
        speed -= 5;

        // Generate new food
        food.x = (rand() % (w / blockSize)) * blockSize;
        food.y = (rand() % (h / blockSize)) * blockSize;
}


        drawSnake(snake,snakeLen,blockSize);

        // Draw scores
        setcolor(WHITE);
        settextstyle(3,0,2);
        char txt[50];
        sprintf(txt,"Score: %d",score);
        outtextxy(20,20,txt);
        sprintf(txt,"Best: %d",bestScore);
        outtextxy(w-180,20,txt);

        // Collisions
        if(snake[0].x<0 || snake[0].x>=w || snake[0].y<0 || snake[0].y>=h) gameOver=true;
        for(int i=1;i<snakeLen;i++) if(snake[0].x==snake[i].x && snake[0].y==snake[i].y) gameOver=true;

        setvisualpage(activePage);  // Show drawn page
        activePage = 1 - activePage; // Swap pages
        delay(speed);
    }

    if(score>bestScore) bestScore=score;
    saveBestScore();

    // Game Over screen
    cleardevice();
    setbkcolor(BLACK);
    setcolor(RED);
    settextstyle(3,0,5);
    outtextxy(w/2-150,h/2-120,(char*)"YOU ARE OUT!");
    setcolor(YELLOW);
    settextstyle(3,0,3);
    char msg[50];
    sprintf(msg,"Your Score: %d",score);
    outtextxy(w/2-120,h/2-40,msg);
    sprintf(msg,"Best Score: %d",bestScore);
    outtextxy(w/2-120,h/2+10,msg);

    setcolor(WHITE);
    outtextxy(w/2-220,h/2+70,(char*)"Press R to Restart, any other key to return");
    
    char choice = getch();
    if(choice=='r' || choice=='R') return playGame(w,h);
    return score;
}

int main(){
    initwindow(800,600,"Snake Game Final");
    int w=getmaxx(), h=getmaxy();
    loadBestScore();
    bool exitGame=false;

    while(!exitGame){
        showMenu(w,h);
        char choice=getch();
        switch(choice){
            case '1': playGame(w,h); break;
            case '2': showInstructions(w,h); break;
            case '3': exitGame=true; break;
            default:
                outtextxy(w/2-150,h/2+230,(char*)"Invalid choice! Try again...");
                delay(800);
                break;
        }
    }
    closegraph();
    return 0;
}
