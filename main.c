#include <stdio.h>
#include <stdlib.h>
#include <math.h>


#define ROWS 20
#define COLS 50

char canvas[ROWS][COLS];

void initializeCanvas()
{
    for(int i=0;i<ROWS;i++)
    {
        for(int j=0;j<COLS;j++)
        {
            canvas[i][j] = '_';
        }
    }
}

void displayCanvas()
{
    for(int i=0;i<ROWS;i++)
    {
        for(int j=0;j<COLS;j++)
        {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }
}

void drawRectangle(int x,int y,int width,int height)
{
    for(int i=y;i<y+height;i++)
    {
        for(int j=x;j<x+width;j++)
        {
            if(i==y || i==y+height-1 ||
               j==x || j==x+width-1)
            {
                canvas[i][j] = '*';
            }
        }
    }
}

void drawLine(int x1,int y1,int x2,int y2)
{
    int dx = x2 - x1;
    int dy = y2 - y1;

    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);

    float xInc = dx / (float)steps;
    float yInc = dy / (float)steps;

    float x = x1;
    float y = y1;

    for(int i=0;i<=steps;i++)
    {
        if((int)x >= 0 && (int)x < COLS &&
           (int)y >= 0 && (int)y < ROWS)
        {
            canvas[(int)y][(int)x] = '*';
        }

        x += xInc;
        y += yInc;
    }
}
void drawTriangle(int x1,int y1,
                  int x2,int y2,
                  int x3,int y3)
{
    drawLine(x1,y1,x2,y2);
    drawLine(x2,y2,x3,y3);
    drawLine(x3,y3,x1,y1);
}
void drawCircle(int xc,int yc,int r)
{
    for(int angle=0; angle<360; angle++)
    {
        double rad = angle * 3.14159 / 180.0;

        int x = xc + r * cos(rad);
        int y = yc + r * sin(rad);

        if(x >= 0 && x < COLS &&
           y >= 0 && y < ROWS)
        {
            canvas[y][x] = '*';
        }
    }
}
int main()
{
    int choice;

    initializeCanvas();

    do
    {
        printf("\n===== 2D Graphics Editor =====\n");
        printf("1. Draw Rectangle\n");
        printf("2. Draw Line\n");
        printf("3. Draw Triangle\n");
        printf("4. Draw Circle\n");
        printf("5. Display Canvas\n");
        printf("6. Clear Canvas\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
            {
                int x,y,w,h;
                printf("Enter x y width height: ");
                scanf("%d %d %d %d",&x,&y,&w,&h);
                drawRectangle(x,y,w,h);
                break;
            }

            case 2:
            {
                int x1,y1,x2,y2;
                printf("Enter x1 y1 x2 y2: ");
                scanf("%d %d %d %d",&x1,&y1,&x2,&y2);
                drawLine(x1,y1,x2,y2);
                break;
            }

            case 3:
            {
                int x1,y1,x2,y2,x3,y3;
                printf("Enter x1 y1 x2 y2 x3 y3: ");
                scanf("%d %d %d %d %d %d",
                      &x1,&y1,&x2,&y2,&x3,&y3);
                drawTriangle(x1,y1,x2,y2,x3,y3);
                break;
            }

            case 4:
            {
                int xc,yc,r;
                printf("Enter centerX centerY radius: ");
                scanf("%d %d %d",&xc,&yc,&r);
                drawCircle(xc,yc,r);
                break;
            }

            case 5:
                displayCanvas();
                break;

            case 6:
                initializeCanvas();
                printf("Canvas cleared.\n");
                break;

            case 7:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while(choice != 7);

    return 0;
}