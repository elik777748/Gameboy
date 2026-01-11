#include <GameBoy.h>
  GameBoy gb;
int x = 2, y = -1;
int rot = 0;
int acc = 1;
int speed = 200;
int level = 0;
int score = 0;
bool Tloss() {
  if (gb.checkBlockCollision(gb.block[rot], x, 0)) {
    return true;
  }
  else {
    return false;
  }
}


byte lblock_1[4][4] = {
  {0, 0, 0, 0},
  {1, 1, 1, 1},
  {0, 0, 0, 0},
  {0, 0, 0, 0}
};
byte lblock_2[4][4] = {
  {0, 0, 1, 0},
  {0, 0, 1, 0},
  {0, 0, 1, 0},
  {0, 0, 1, 0}
};

byte Jblock_1[4][4] = {
  {0, 0, 1, 0},
  {0, 0, 1, 0},
  {0, 1, 1, 0},
  {0, 0, 0, 0}
};
byte Jblock_2[4][4] = {
  {0, 1, 0, 0},
  {0, 1, 1, 1},
  {0, 0, 0, 0},
  {0, 0, 0, 0}
};
byte Jblock_3[4][4] = {
  {0, 0, 1, 1},
  {0, 0, 1, 0},
  {0, 0, 1, 0},
  {0, 0, 0, 0}
};
byte Jblock_4[4][4] = {
  {0, 0, 0, 0},
  {0, 1, 1, 1},
  {0, 0, 0, 1},
  {0, 0, 0, 0}
};
byte Jblock_in_1[4][4] = {
  {0, 0, 1, 0},
  {0, 0, 1, 0},
  {0, 0, 1, 1},
  {0, 0, 0, 0}
};
byte Jblock_in_2[4][4] = {
  {0, 0, 0, 0},
  {0, 1, 1, 1},
  {0, 1, 0, 0},
  {0, 0, 0, 0}
};
byte Jblock_in_3[4][4] = {
  {0, 1, 1, 0},
  {0, 0, 1, 0},
  {0, 0, 1, 0},
  {0, 0, 0, 0}
};
byte Jblock_in_4[4][4] = {
  {0, 0, 0, 1},
  {0, 1, 1, 1},
  {0, 0, 0, 0},
  {0, 0, 0, 0}
};
byte Sblock_1[4][4] = {
  {0, 0, 1, 0},
  {0, 1, 1, 0},
  {0, 1, 0, 0},
  {0, 0, 0, 0}
};
byte Sblock_2[4][4] = {
  {0, 1, 1, 0},
  {0, 0, 1, 1},
  {0, 0, 0, 0},
  {0, 0, 0, 0}
};

byte Sblock_in_1[4][4] = {
  {0, 1, 0, 0},
  {0, 1, 1, 0},
  {0, 0, 1, 0},
  {0, 0, 0, 0}
};
byte Sblock_in_2[4][4] = {
  {0, 0, 1, 1},
  {0, 1, 1, 0},
  {0, 0, 0, 0},
  {0, 0, 0, 0}
};

byte Tblock_1[4][4] = {
  {0, 0, 0, 0},
  {0, 1, 1, 1},
  {0, 0, 1, 0},
  {0, 0, 0, 0}
};
byte Tblock_2[4][4] = {
  {0, 0, 1, 0},
  {0, 1, 1, 0},
  {0, 0, 1, 0},
  {0, 0, 0, 0}
};
byte Tblock_3[4][4] = {
  {0, 0, 1, 0},
  {0, 1, 1, 1},
  {0, 0, 0, 0},
  {0, 0, 0, 0}
};
byte Tblock_4[4][4] = {
  {0, 0, 1, 0},
  {0, 0, 1, 1},
  {0, 0, 1, 0},
  {0, 0, 0, 0}
};
byte OBlock[4][4] = {
  {0, 0, 0, 0},
  {0, 1, 1, 0},
  {0, 1, 1, 0},
  {0, 0, 0, 0}
};

int enemy_x = 2;
int car_speed = 140;
int mycar_x = 2;
int mycar_y = 12;
volatile int line_y = 0;
byte paddle[3] = {1, 1, 1};
int paddleX = 3;
int paddleY = 14;
int ballX = 4;
int ballY = 13;
int directionX = 1;
int directionY = -1;
bool display[8][16];
bool stateLevel = true;
int numLevel = 1;
int countBricks = 0;
int playerX, playerY;
int playerDirX, playerDirY;
int enemyX, enemyY;
int snakeX[100];
int snakeY[100];
int up = 0;
int right = 1;
int bottom = 2;
int left = 3;
int direction = right;
int lenSnake = 2;
int eatX;
int eatY;

bool Awin() {
  if (score >= countBricks) {
    return true;

  }
  return false;
}

byte WIN[16][8]
= {
  {0, 0, 1, 0, 0, 0, 1, 0},
  {0, 0, 1, 0, 0, 0, 1, 0},
  {0, 0, 1, 0, 1, 0, 1, 0},
  {0, 0, 0, 1, 0, 1, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 1, 1, 1, 0, 0},
  {0, 0, 0, 0, 1, 0, 0, 0},
  {0, 0, 0, 0, 1, 0, 0, 0},
  {0, 0, 0, 1, 1, 1, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 1, 0, 0, 0, 1, 0},
  {0, 0, 1, 1, 0, 0, 1, 0},
  {0, 0, 1, 0, 1, 0, 1, 0},
  {0, 0, 1, 0, 0, 1, 1, 0},
  {0, 0, 1, 0, 0, 0, 1, 0}
};

byte GG[16][8]
= {
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 1, 1, 1, 1, 0, 0},
  {0, 1, 0, 0, 0, 0, 1, 0},
  {0, 1, 0, 1, 0, 0, 1, 0},
  {0, 1, 0, 1, 0, 0, 1, 0},
  {0, 0, 1, 1, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 1, 1, 1, 1, 0, 0},
  {0, 1, 0, 0, 0, 0, 1, 0},
  {0, 1, 0, 1, 0, 0, 1, 0},
  {0, 1, 0, 1, 0, 0, 1, 0},
  {0, 0, 1, 1, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0}
};

bool Aloss()
{
  if (ballY >= 14)
  {
    return true;

  }
  else
  {
    return false;

  }
}

byte Block_level_1[4][8] = {
  {0, 1, 0, 1, 0, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0},
  {0, 1, 0, 1, 0, 1, 0, 1}
};
byte Block_level_2[4][8] = {
  {0, 0, 0, 1, 0, 0, 0, 1},
  {1, 0, 0, 0, 1, 0, 1, 0},
  {0, 1, 0, 1, 0, 0, 0, 1}
};
byte Block_level_3[4][8] = {
  {0, 1, 0, 1, 0, 1, 0, 0},
  {0, 0, 1, 0, 1, 0, 0, 0},
  {0, 0, 0, 1, 0, 0, 0, 0}
};

byte Block_level_4[4][8] = {
  {0, 1, 0, 1, 0, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0},
  {0, 1, 0, 1, 0, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0}
};
byte ARROWS[8][8] = {
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 1, 0, 0, 1, 0, 0},
  {0, 1, 1, 0, 0, 1, 1, 0},
  {1, 1, 1, 0, 0, 1, 1, 1},
  {0, 1, 1, 0, 0, 1, 1, 0},
  {0, 0, 1, 0, 0, 1, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0}
};
byte CAR[8][8] = {
  {1, 1, 0, 1, 0, 0, 0, 1},
  {1, 0, 1, 0, 0, 0, 0, 1},
  {0, 1, 1, 1, 0, 0, 0, 0},
  {1, 0, 1, 0, 0, 0, 0, 1},
  {1, 0, 0, 0, 0, 1, 0, 1},
  {0, 0, 0, 0, 1, 1, 1, 0},
  {1, 0, 0, 0, 0, 1, 0, 1},
  {1, 0, 0, 0, 1, 0, 1, 1}
};

byte SNAKE[8][8] = {
  {0, 1, 0, 0, 0, 0, 0, 0},
  {0, 1, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 1, 1, 0, 1},
  {0, 0, 0, 0, 1, 0, 0, 0},
  {0, 0, 0, 1, 1, 0, 0, 0},
  {0, 1, 1, 1, 0, 0, 0, 0},
  {0, 1, 0, 0, 0, 0, 0, 0}
};

byte TETRIS[8][8] = {
  {0, 0, 0, 1, 0, 0, 0, 0},
  {0, 0, 0, 1, 1, 0, 0, 0},
  {0, 0, 0, 0, 1, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 1, 1, 0, 0, 0, 0},
  {0, 1, 1, 1, 0, 1, 1, 0},
  {0, 1, 0, 1, 1, 1, 1, 1},
  {1, 1, 1, 1, 1, 1, 1, 0}
};
byte ARKANOID[8][8] = {
  {0, 1, 0, 1, 0, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0},
  {0, 1, 0, 1, 0, 1, 0, 1},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 1, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 1, 1, 1, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0}
};


  int modeCount = 0;
 int modes = 0;
  int modeSelector(){
    if (gb.getKey() == 4)
    {
      modeCount++;
      delay(250);
      if (modeCount > 3)
      {
        modeCount = 0;

      }

    }
    else if (gb.getKey() == 5)
    {
      modeCount--;
      delay(250);
      if (modeCount < 0)
      {
        modeCount = 3;
      }
    }
    return modeCount;
  }
  
void setup() {
gb.begin(10);
 snakeX[0] = 4;
 snakeY[0] = 7;
 randomSeed(analogRead(2));
 makeFruit(); 
  playerCar(mycar_x, mycar_y);
    createBlock(random(0, 7));
}

void loop() {


  
  if (gb.getKey() == 3 and modeSelector() == 0) {
    gb.clearDisplay();
    modes = 1;
  } else if (gb.getKey() == 3 and modeSelector() == 1) {
    gb.clearDisplay();
    modes = 2;
  } else if (gb.getKey() == 3 and modeSelector() == 2) {
    gb.clearDisplay();
    modes = 3;
  } else if (gb.getKey() == 3 and modeSelector() == 3) {
    gb.clearDisplay();
    modes = 4;
  } else if (gb.getKey() == 2) {
    gb.clearDisplay();
    modes = 0;
  }
  switchMode (modes);
}
void drawPaddle(byte arr[3], int x, int y) {
  for (int i = 0; i < 3; i++) {
    if (arr[i] == 1) {
      gb.drawPoint(x + i, y);
    }
  }
}

void makePaddle()
{
  if (gb.getKey() == 4 && paddleX > 0)
  {
    paddleX--;

  }
  if (gb.getKey() == 5 && paddleX < 5)
  {
    paddleX++;

  }
}


void ball() {
  ballX += directionX;
  ballY += directionY;
  checkCollision();
  gb.drawPoint(ballX, ballY);
}

void checkCollision() {
  if (ballX <= 0 || ballX >= 7) directionX = -directionX;
  if (ballY <= 0 || ballY >= 15) directionY = -directionY;
  if (ballY == paddleY - 1 && ballX >= paddleX && ballX <= paddleX + 3 ) {
    directionY = -1;
  }
  if (gb.checkCollision(ballX, ballY)) {
    gb.wipePoint(ballX, ballY);
    directionY = 1;
    score++;
  }
}


void drawBricks(byte arr[4][8]) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 8; j++) {
      if (arr[i][j] == 1) {
        gb.memDisplay(j, i);
        countBricks++;
      }

    }

  }
}

void memClear() {
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 16; j++) {
      display[i][j] = false;
    }
  }
}

void createLevel()
{
  memClear();
  if (numLevel == 1 && stateLevel)
  {
    gb.clearDisplay();
    drawBricks(Block_level_1);
    stateLevel = false;

  }
  else if (numLevel == 2 && stateLevel)
  {
    gb.clearDisplay();
    drawBricks(Block_level_2);
    stateLevel = false;

  }
  else if (numLevel == 3 && stateLevel)
  {
    gb.clearDisplay();
    drawBricks(Block_level_3);
    stateLevel = false;

  }
  else if (numLevel == 4 && stateLevel)
  {
    gb.clearDisplay();
    drawBricks(Block_level_4);
    stateLevel = false;

  }
   else if (numLevel == 5 )
  {
      for (int i = 0; i < 8; i++) {
      for (int j = 0; j < 16; j++) {
        gb.wipePoint(i, j);
        gb.setLed(i, j, GG[j][i]);
        delay(200);
      }
    }
    delay(3000);
    stateLevel = false;
countBricks = 100;
  }
  
}

void restart()
{
  paddleX = 3;
  paddleY = 14;
  ballX = 4;
  ballY = 13;
  directionX = 1;
  directionY = -1;
  stateLevel = true;
  createLevel();
  score = 0;
}
void mainMenu() {
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      gb.wipePoint(i, j);
      gb.setLed(i, j, ARROWS[j][i]);
    }
  }
  if (modeSelector() == 0) {
    for (int i = 0; i < 8; i++) {
      for (int j = 0; j < 8; j++) {
        gb.wipePoint(i, 8 + j);
        gb.setLed(i, 8 + j, CAR[j][i]);
      }
    }
  }
  if (modeSelector() == 1) {
    for (int i = 0; i < 8; i++) {
      for (int j = 0; j < 8; j++) {
        gb.wipePoint(i, 8 + j);
        gb.setLed(i, 8 + j, SNAKE[j][i]);
      }
    }
  }
  if (modeSelector() == 2) {
    for (int i = 0; i < 8; i++) {
      for (int j = 0; j < 8; j++) {
        gb.wipePoint(i, 8 + j);
        gb.setLed(i, 8 + j, TETRIS[j][i]);
      }
    }
  }
  if (modeSelector() == 3) {
    for (int i = 0; i < 8; i++) {
      for (int j = 0; j < 8; j++) {
        gb.wipePoint(i, 8 + j);
        gb.setLed(i, 8 + j, ARKANOID[j][i]);
      }
    }
  }
}
void drawFruit() 
{
 gb.drawPoint(eatX, eatY);
 }
 
void makeFruit() {
 eatX = random(0, 8);
 eatY = random(0, 16);
}
void playerMovement() {
  if (gb.getKey() == 4) {
    playerDirX = -1;
    playerDirY = 0;
  } else if (gb.getKey() == 5) {
    playerDirX = 1;
    playerDirY = 0;
  } else if (gb.getKey() == 6) {
    playerDirX = 0;
    playerDirY = 1;
  } else if (gb.getKey() == 3) {
    playerDirX = 0;
    playerDirY = -1;
  }

  playerX += playerDirX;
  playerY += playerDirY;

  if (playerX > 7) playerX = 0;
  if (playerX < 0) playerX = 7;
  if (playerY > 15) playerY = 0;
  if (playerY < 0) playerY = 15;
}

void checkEncounter() {
  if (playerX == enemyX && playerY == enemyY) {
    enemyX = random(0, 8);
    enemyY = random(0, 16);
  }
}

void SmakeMove() 
{


 if (gb.getKey() == 4 && direction != right)
 {
 direction = left;
 }
 if (gb.getKey() == 5 && direction != left)
 {
 direction = right;
 }
 if (gb.getKey() == 6 && direction != up)
 {
 direction = bottom;
 }
 if (gb.getKey() == 3 && direction != bottom)
 {
 direction = up;
 } 
}

void move() {
  for (int i = lenSnake - 1; i > 0; i--) {
    snakeX[i] = snakeX[i - 1];
    snakeY[i] = snakeY[i - 1];
  }
  if (direction == up) {
    if (snakeY[0] == 0) {
      snakeY[0] = 15;
    }
    else {
      snakeY[0]--;
    }
  }
  if (direction == bottom) {
    if (snakeY[0] == 15) {
      snakeY[0] = 0;
    }
    else {
      snakeY[0]++;
    }
  }
  if (direction == left) {
    if (snakeX[0] == 0) {
      snakeX[0] = 7;
    }
    else {
      snakeX[0]--;
    }
  }
  if (direction == right) {
    if (snakeX[0] == 7) {
      snakeX[0] = 0;
    }
    else {
      snakeX[0]++;
    }
  }

}

void drawSnake() {
  for (int i = 0; i < lenSnake; i++) {
    gb.drawPoint(snakeX[i], snakeY[i]);
  }
}




void Sloss() {
 delay(2000);
 gb.clearDisplay();
 direction = right;
 eatX = random(0, 8);
 eatY = random(0, 16);
 lenSnake = 2;
 snakeX[0] = 4;
 snakeY[0] = 7;
}

void CmainRaicing() {
    enemy_x = random(0, 10);
    if (enemy_x > 5) {
        enemy_x = 2;
    } else {
        enemy_x = 5;
    }

    for (int enemy_y = -3; enemy_y < 16; enemy_y++) {
        createLine(enemy_y);
        createLine(enemy_y + 5);
        createLine(enemy_y + 10);
        createLine(enemy_y + 15);
        createLine(enemy_y - 5);
        createLine(enemy_y - 10);
        createLine(enemy_y - 15);
        enemyCar(enemy_x, enemy_y + 4);

        if (gb.getKey() == 4) {
            mycar_x = 2;
            clearPlayerCar(5, 12);
        } else if (gb.getKey() == 5) {
            mycar_x = 5;
            clearPlayerCar(2, 12);
        }

        playerCar(mycar_x, mycar_y);

        if (Collision(mycar_x, mycar_y, enemy_x, enemy_y)) {
            gb.testMatrix(10);
            gb.clearDisplay();
            return;
        }

        delay(car_speed);

        clearLine(enemy_y);
        clearLine(enemy_y + 5);
        clearLine(enemy_y + 10);
        clearLine(enemy_y + 15);
        clearLine(enemy_y - 5);
        clearLine(enemy_y - 10);
        clearLine(enemy_y - 15);
        clearEnemyCar(enemy_x, enemy_y + 4);
    }
}

bool Collision(int mycar_x, int mycar_y, int enemy_car_x, int enemy_car_y) {
    if (mycar_y >= enemy_car_y - 1 && mycar_y <= enemy_car_y + 3 && mycar_x == enemy_car_x) {
        return true;
    }
    return false;
}


void enemyCar(int x, int y) {
    gb.drawPoint(x, y);
    gb.drawPoint(x, y - 1);
    gb.drawPoint(x - 1, y - 1);
    gb.drawPoint(x + 1, y - 1);
    gb.drawPoint(x, y - 2);
    gb.drawPoint(x - 1, y - 3);
    gb.drawPoint(x + 1, y - 3);
}

void clearEnemyCar(int x, int y) {
    gb.wipePoint(x, y);
    gb.wipePoint(x, y - 1);
    gb.wipePoint(x - 1, y - 1);
    gb.wipePoint(x + 1, y - 1);
    gb.wipePoint(x, y - 2);
    gb.wipePoint(x - 1, y - 3);
    gb.wipePoint(x + 1, y - 3);
}

void playerCar(int x, int y) {
    gb.drawPoint(x, y);
    gb.drawPoint(x, y + 1);
    gb.drawPoint(x - 1, y + 1);
    gb.drawPoint(x + 1, y + 1);
    gb.drawPoint(x, y + 2);
    gb.drawPoint(x - 1, y + 3);
    gb.drawPoint(x + 1, y + 3);
}

void clearPlayerCar(int x, int y) {
    gb.wipePoint(x, y);
    gb.wipePoint(x, y + 1);
    gb.wipePoint(x - 1, y + 1);
    gb.wipePoint(x + 1, y + 1);
    gb.wipePoint(x, y + 2);
    gb.wipePoint(x - 1, y + 3);
    gb.wipePoint(x + 1, y + 3);
}

void createLine(int y) {
    gb.drawPoint(0, y);
    gb.drawPoint(0, y + 1);
    gb.drawPoint(0, y + 2);
    gb.drawPoint(7, y);
    gb.drawPoint(7, y + 1);
    gb.drawPoint(7, y + 2);
}

void clearLine(int y) {
    gb.wipePoint(0, y);
    gb.wipePoint(0, y + 1);
    gb.wipePoint(0, y + 2);
    gb.wipePoint(7, y);
    gb.wipePoint(7, y + 1);
    gb.wipePoint(7, y + 2);
}

void drawBlock(byte arr[4][4], int x, int y) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (arr[j][i] == 1) {
        gb.drawPoint(x + i, y + j);
      }
    }
  }
}
void TmakeMove() {
  if (gb.getKey() == 4) {
    if (!gb.checkBlockCollision(gb.block[rot], x - 1, y)) {
      x--;
    }
  }
  if (gb.getKey() == 5) {
    if (!gb.checkBlockCollision(gb.block[rot], x + 1, y)) {
      x++;
    }
  }
  if (gb.getKey() == 1) {
    if (!gb.checkBlockCollision(gb.block[rot + 1], x + 1, y)) {
      if (rot == 3) {
        rot = 0;
      } else {
        rot++;
      }
    }
  }
  if (gb.getKey() == 6) {
    acc = 4;
  } else {
    acc = 1;
  }
}
void createBlock(int num) {
  x = 2; y = -1; rot = random(0, 4);
  if (num == 0) gb.generateBlock(gb.block, lblock_1, lblock_2, lblock_1, lblock_2);
  if (num == 1) gb.generateBlock(gb.block, Jblock_1, Jblock_2, Jblock_3, Jblock_4);
  if (num == 2) gb.generateBlock(gb.block, Jblock_in_1, Jblock_in_2, Jblock_in_3, Jblock_in_4);
  if (num == 3) gb.generateBlock(gb.block, Sblock_1, Sblock_2, Sblock_1, Sblock_2);
  if (num == 4) gb.generateBlock(gb.block, Sblock_in_1, Sblock_in_2, Sblock_in_1, Sblock_in_2);
  if (num == 5) gb.generateBlock(gb.block, Tblock_1, Tblock_2, Tblock_3, Tblock_4);
  if (num == 6) gb.generateBlock(gb.block, OBlock, OBlock, OBlock, OBlock);
}


void switchMode (int mode) {
  switch (mode) {
    case 0: mainMenu();
      break;
    case 1: gameCar();
      break;
    case 2: gameSnake();
      break;
    case 3: gameTetris();
      break;
    case 4: gameArkanoid();
  }
}
void gameCar(){
   CmainRaicing();
}
void gameSnake(){
  
  SmakeMove();
   move();
   gb.clearDisplay();
   drawSnake();
   drawFruit();
   delay(250);
   if ((snakeX[0] == eatX) and (snakeY[0] == eatY)) 
    {
      lenSnake++;
      makeFruit();
      
    }
    for (int i = lenSnake - 1; i > 0; i--) 
    {
if(snakeX[0] == snakeX[i] && snakeY[0] == snakeY[i]){
 for(int i = 0; i <= 8; i++){ 
  for(int sdf = 0; sdf <= 16; sdf++){ 
    gb.drawPoint(i, sdf);
    delay(25);
  }
 }


 delay(10);
 Sloss();
 
 }
 }
}
void gameTetris(){
  
  if (Tloss() == true) {


    for (int i = 0; i < 8; i++) {
      for (int j = 0; j < 16; j++) {
        gb.wipePoint(i, j);
      }
    }
   
    gb.testMatrix(10);

  }



  TmakeMove();
  if (gb.checkBlockCollision(gb.block[rot], x, y + 1)) {
    gb.memBlock(gb.block[rot], x, y);
    int lines = gb.fullLine();
    if (lines != 0) {
      score += lines;
      level += lines;
    }

    createBlock(random(0, 7));
  }
  else {
    y++;
  }
  gb.drawDisplay();
  drawBlock(gb.block[rot], x, y);
  delay(speed / acc);

}
void gameArkanoid(){
 createLevel();
 ball();
  makePaddle();
  drawPaddle(paddle, paddleX, paddleY);
  delay(100);
  gb.drawDisplay();
  if (Aloss() == true) {
    for (int i = 0; i < 8; i++) {
      for (int j = 0; j < 16; j++) {
        gb.wipePoint(i, j);
      }
    }
    memClear();
    gb.testMatrix(10);
    countBricks = 0;
    restart();

  }

  if (Awin() == true) {
    for (int i = 0; i < 8; i++) {
      for (int j = 0; j < 16; j++) {
        gb.wipePoint(i, j);
        gb.setLed(i, j, WIN[j][i]);
      }
    }
    delay(2000);
    gb.clearDisplay();
    score = 0;
    numLevel++;
    restart();

  }
 
}
