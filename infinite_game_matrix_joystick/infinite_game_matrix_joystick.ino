// Broches de la matrice LED
#define ROW_1 2
#define ROW_2 3
#define ROW_3 4
#define ROW_4 5
#define ROW_5 6
#define ROW_6 7
#define ROW_7 8
#define ROW_8 9

#define COL_1 10
#define COL_2 11
#define COL_3 12
#define COL_4 13
#define COL_5 A0
#define COL_6 A1
#define COL_7 A2
#define COL_8 A3

const byte rows[8] = {ROW_1, ROW_2, ROW_3, ROW_4, ROW_5, ROW_6, ROW_7, ROW_8};
const byte cols[8] = {COL_1, COL_2, COL_3, COL_4, COL_5, COL_6, COL_7, COL_8};

// Joystick
#define JOY_X A4
#define JOY_Y A5

int playerX = 4;
int playerY = 4;

int fruitX;
int fruitY;

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 8; i++) {
    pinMode(rows[i], OUTPUT);
    pinMode(cols[i], OUTPUT);
  }

  clearMatrix();

  // Générer une position de fruit différente du joueur
  do {
    fruitX = random(0, 8);
    fruitY = random(0, 8);
  } while (fruitX == playerX && fruitY == playerY);  // éviter même position
}

void loop() {
  // Lire joystick
  int xVal = analogRead(JOY_X);
  int yVal = analogRead(JOY_Y);

  // Déplacement
  if (xVal < 400) playerX--;
  if (xVal > 600) playerX++;
  if (yVal < 400) playerY--;
  if (yVal > 600) playerY++;

  // Empêcher de sortir de la matrice
  playerX = constrain(playerX, 0, 7);
  playerY = constrain(playerY, 0, 7);

  // Collision : le joueur mange la pomme
  if (playerX == fruitX && playerY == fruitY) {
    // Nouvelle position de pomme différente du joueur
    do {
      fruitX = random(0, 8);
      fruitY = random(0, 8);
    } while (fruitX == playerX && fruitY == playerY);
  }

  clearMatrix();

  // Afficher la pomme
  lightUp(fruitX, fruitY);

  // Afficher le joueur
  lightUp(playerX, playerY);

  delay(200);
}

void lightUp(int x, int y) {
  digitalWrite(rows[y], LOW);
  digitalWrite(cols[x], HIGH);
}

void clearMatrix() {
  for (int i = 0; i < 8; i++) {
    digitalWrite(rows[i], HIGH);
    digitalWrite(cols[i], LOW);
  }
}
