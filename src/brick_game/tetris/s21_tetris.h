/// @file

#ifndef S21_TETRIS_H
#define S21_TETRIS_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>

#define FIELD_HEIGHT 20
#define FIELD_WIDTH 10

#define NEXT_HEIGHT 6
#define NEXT_WIDTH 9

#define TYPE_COUNT 7
#define ROTATION_POSITION_COUNT 4

#define START_ORDINATE_PLACE 0

/// @brief Информация о пользовательском действии
typedef enum {
  Start,
  Pause,
  Terminate,
  Left,
  Right,
  Up,
  Down,
  Action
} UserAction_t;

/// @brief Информация об игре.
typedef struct {
  int **field;
  int **next;
  int score;
  int high_score;
  int level;
  int speed;
  int pause;
} GameInfo_t;

/// @brief Состояние игры.
typedef enum { kGameStart, kSpawn, kMoving, kCollided, kGameOver } GameStatus;

/// @brief Тип фигуры.
typedef enum { kI, kL, kJ, kO, kS, kT, kZ } FigureType;
/// @brief Позиция вращения фигуры.
typedef enum { kFirst, kSecond, kThird, kForth } RotationPosition;
/// @brief Координаты пивот-поинта фигуры.
typedef struct {
  int x;
  int y;
} Coordinates;

/// @brief Координаты относительно пивот-поинта для окружающих его элементов
/// фигуры.
typedef struct {
  Coordinates element[3];
} Templates;

/// @brief Параметры фигуры (тип, угол вращения, координаты).
typedef struct {
  FigureType type;
  RotationPosition rotation_position;
  Coordinates place;
} FigureInfo;

/// @brief Вид столкновения
typedef enum {
  kNoCollision,
  kOverlay,
  kBottomCollision,
  kTopCollision
} CollisionType;

/// @brief Вид пикселя (для отрисовки)
typedef enum { kEmptySpace, kBoundary, kFigure } PixelType;

/// @brief Данные об игре
typedef struct {
  GameInfo_t game_info;
  UserAction_t action;
  bool hold;
  FigureInfo current_figure;
  FigureInfo next_figure;
  GameStatus game_status;
  long long start_ms;
} TetrisInfo;

void userInput(UserAction_t action, bool hold);
GameInfo_t updateCurrentState();

// logic

void s21_UpdateInfo(TetrisInfo **info);

bool s21_InitGame();
void s21_CreateField(int ***field, int height, int width);
void s21_ClearField(int **field, int height, int width);
void s21_EndGame();

long long s21_GetTimeInMillisec();

GameInfo_t s21_GameProcess();

void s21_Start(TetrisInfo *info);
void s21_CreateFigure(FigureInfo *figure);
void s21_FigureProcess(int **pixel, FigureInfo *figure, int process_sign);
Templates s21_CreateTemplates(FigureInfo *figure);

void s21_Spawn(TetrisInfo *info);
void s21_SpawnFigure(FigureInfo *figure, int field_width);

void s21_Moving(TetrisInfo *info);
void s21_MovementProcess(TetrisInfo *info);

int s21_IsCollision(GameInfo_t *info, FigureInfo *figure);
void s21_CollisionProcess(TetrisInfo *info);
bool s21_OutOfBoundary(int x, int y, const Templates *template);
void s21_Reposition(FigureInfo *current_figure, UserAction_t action);
void s21_ChangeCurrentFigure(FigureInfo *current_figure,
                             FigureInfo *next_figure);

int s21_DeleteFilledRows(GameInfo_t *info);
void s21_DeleteRow(GameInfo_t *info, int filled_row);
void s21_Scoring(GameInfo_t *info, int filled_rows);
void s21_LevelUp(GameInfo_t *info);

void s21_GameOver(TetrisInfo *info);

#endif
