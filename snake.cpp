#include <iostream>
#include <bits/stdc++.h>
#include <conio.h>
#include<chrono>
using namespace std;

class snake
{
public:
    int x, y, fruitx, fruity, score, gameover, height, width, flag, snakex[100], snakey[100], length, p = 0,level= 1;
    void setup()
    {
        cout << "Enter Height: ";
        cin >> height;
        cout << "Enter Width: ";
        cin >> width;
        x = height / 2;
        y = width / 2;
        fruitx = rand() % (height - 2);
        fruity = rand() % (width - 2);
        score = 0;
        gameover = 0;
        length = 1;
        snakex[0] = x;
        snakey[0] = y;
    }

    void draw()
    {
        this_thread::sleep_for(0.1s);
        system("cls");
        for (int i = 0; i < height; i++)
        {
            for (int j = 0; j < width; j++)
            {
                if (i == 0 || i == height - 1)
                {
                    if (j == 0 || j == width - 1)
                        cout << "-";
                    else
                        cout << "=";
                }
                else if (j == 0 || j == width - 1)
                {
                    cout << "|";
                }
                else if (i == x && j == y)
                {
                    cout << "O";
                }
                else if (i == fruitx && j == fruity)
                {
                    cout << "*";
                }
                else
                {
                    bool flag = false;
                    for (int k = 0; k < length; k++)
                    {
                        if (snakex[k] == i && snakey[k] == j)
                        {
                            cout << "#";
                            flag = true;
                            break;
                        }
                    }
                    if (!flag)
                    {
                        cout << " ";
                    }
                }
            }
            cout << "\n";
        }
        cout << "Score: " << score << endl;
        cout<< "Level: "<<level<<endl;
    }

    void input()
    {
        if (kbhit())
        {
            switch (getch())
            {
            case 'w':
                flag = 1;
                break;
            case 'a':
                flag = 2;
                break;
            case 's':
                flag = 3;
                break;
            case 'd':
                flag = 4;
                break;
            }
        }
    }

    void run()
    {
        int prvx, prvy, prv2x, prv2y;
        prvx = snakex[length - 1];
        prvy = snakey[length - 1];
        snakex[length - 1] = x;
        snakey[length - 1] = y;
        for (int i = length - 1; i > 0; i--)
        {
            prv2x = snakex[i - 1];
            prv2y = snakey[i - 1];
            snakex[i] = prv2x;
            snakey[i] = prv2y;
        }
        switch (flag)
        {
        case 1:
            if (x > 0)
                x--;
            break;
        case 2:
            if (y > 0)
                y--;
            break;
        case 3:
            if (x < height - 1)
                x++;
            break;
        case 4:
            if (y < width - 1)
                y++;
            break;
        }
        if (x == fruitx && y == fruity)
        {
            do
            {
                fruitx = rand() % (height - 2);
                fruity = rand() % (width - 2);
            } while (fruitx == 0 || fruity == 0 || fruitx == height - 1 || fruity == width - 1);
            length++;
            score += 10;
            if(score>=50){
                level = 2;
            }
            else if(score>=100){
                level = 3;
            }
        }

        if (x == 0 || x == height || y == 0 || y == width)
        {
            if (level == 1)
            {
                if (x == 0)
                    x = height;
                else if (x == height)
                    x = 0;
                else if (y == 0)
                    y = width;
                else
                    y = 0;
            }
            else
                gameover = 1;
        }

       if(level==2 || level==3){
           if (x == height - 1 || y == width - 1 || x == 0 || y == 0)
           {
               gameover = 1;
           }
       }
        else if(level == 3)
        {
            for (int i = 1; i < length; i++)
            {
                if (snakex[i] == x && snakey[i] == y)
                {
                    gameover = 1;
                }
            }
        }
        snakex[0] = x;
        snakey[0] = y;
       
    }
}obj;

int main()
{
    obj.setup();
        while (!obj.gameover)
        {
            obj.input();
            obj.draw();
            obj.run();
        }
        cout << "Game Over!" << endl;
}
