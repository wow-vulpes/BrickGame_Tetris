/// @file

#include "s21_tetris.h"

/// @brief Обработка действия пользователя.
/// @param action Действие, которое хочет совершить пользователь.
/// @param hold Флаг, отвечающий за зажатие клавиши.
void userInput(UserAction_t action, bool hold) {
  TetrisInfo *info = NULL;
  s21_UpdateInfo(&info);
  info->action = action;
  info->hold = hold;
}

/// @brief Получает данные для отрисовки игры в интерфейсе.
/// @return Информация о текущем состоянии игры.
GameInfo_t updateCurrentState() { return s21_GameProcess(); }

/// @brief Служит временным контейнером для информации об игре.
/// @param info Информация об игре.
void s21_UpdateInfo(TetrisInfo **info) {
  static TetrisInfo tetris;

  if (info) {
    if (*info) {
      tetris = **info;
    } else {
      *info = &tetris;
    }
  }
}

/// @brief Инициализация игры.
/// @return Статус инициализации (true - успешно инициализирована, false -
/// инициализация не прошла)
bool s21_InitGame() {
  TetrisInfo *info = NULL;
  s21_UpdateInfo(&info);

  bool init_status = true;

  s21_CreateField(&info->game_info.field, FIELD_HEIGHT, FIELD_WIDTH);
  s21_CreateField(&info->game_info.next, NEXT_HEIGHT, NEXT_WIDTH);

  if (info->game_info.field && info->game_info.next) {
    FILE *read_high_score = fopen("high_score.txt", "r");
    if (read_high_score) {
      char buffer[11] = {};
      fgets(buffer, 11, read_high_score);
      if (buffer[0]) {
        info->game_info.high_score = atoi(buffer);
      }
      fclose(read_high_score);
    }
  } else {
    s21_EndGame();
    init_status = false;
  }

  return init_status;
}

/// @brief Создает пустое поле заданной высоты и ширины.
/// @param field Указатель на начало поля.
/// @param height  Высота поля.
/// @param width  Ширина поля.
void s21_CreateField(int ***field, int height, int width) {
  *field = malloc(sizeof(int *) * height + sizeof(int) * width * height);

  if (*field) {
    int *field_ptr = (int *)(*field + height);
    for (int i = 0; i < height; i++) {
      (*field)[i] = field_ptr + width * i;
    }
  }
}

/// @brief Очищает поле.
/// @param field Указатель на начало поля.
/// @param height Высота поля.
/// @param width Ширина поля.
void s21_ClearField(int **field, int height, int width) {
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      field[i][j] = kEmptySpace;
    }
  }
}

/// @brief Завершение игры. Освобождает выделенную память.
void s21_EndGame() {
  TetrisInfo *info = NULL;
  s21_UpdateInfo(&info);

  if (info->game_info.field) {
    free(info->game_info.field);
  }
  if (info->game_info.next) {
    free(info->game_info.next);
  }
}

/// @brief Переводит текущее время в миллисекунды.
/// @return Текущее время в миллисекундах.
long long s21_GetTimeInMillisec() {
  struct timeval tv;
  gettimeofday(&tv, NULL);
  long long time = (long long)tv.tv_sec * 1000 + tv.tv_usec / 1000;

  return time;
}

/// @brief Основная функция, осуществляющая игровой процесс с помощью конечного
/// автомата (смены состояний).
GameInfo_t s21_GameProcess() {
  TetrisInfo *info = NULL;
  s21_UpdateInfo(&info);

  switch (info->game_status) {
    case kGameStart:
      s21_Start(info);
      break;
    case kSpawn:
      s21_Spawn(info);
      break;
    case kMoving:
      s21_Moving(info);
      break;
    case kCollided:
      s21_CollisionProcess(info);
      break;
    case kGameOver:
      s21_GameOver(info);
      break;
  }

  return info->game_info;
}

/// @brief Начинает игровой процесс (запускает таймер, генерирует фигуры и
/// переводит программу в состояние спавна).
/// @param info Информация об игре.
void s21_Start(TetrisInfo *info) {
  if (info->action == Start && info->hold) {
    info->start_ms = s21_GetTimeInMillisec();
    srand(time(NULL));
    s21_CreateFigure(&info->current_figure);
    s21_CreateFigure(&info->next_figure);
    info->game_info.level = 1;
    info->game_info.speed = 1;
    s21_ClearField(info->game_info.field, FIELD_HEIGHT, FIELD_WIDTH);
    s21_ClearField(info->game_info.next, NEXT_HEIGHT, NEXT_WIDTH);
    info->game_status = kSpawn;
  }
}

/// @brief Создает новую фигуру.
/// @param figure Указатель на параметры фигуры.
void s21_CreateFigure(FigureInfo *figure) {
  figure->type = rand() % TYPE_COUNT;
  figure->rotation_position = rand() % ROTATION_POSITION_COUNT;
}

/// @brief В зависимости от знака может заполнить фигуру,
/// сделать ее границей поля или удалить.
/// @param field Указатель на начало поля.
/// @param figure Фигура, над которой будет осуществлен процесс.
/// @param process_sign 2 - заполнение фигуры, 1 - формирование из фигуры
/// границы или 0 - удаление фигуры с поля
void s21_FigureProcess(int **field, FigureInfo *figure, int process_sign) {
  field[figure->place.y][figure->place.x] = process_sign;

  Templates template = s21_CreateTemplates(figure);

  for (int i = 0; i < 3; i++) {
    int x = figure->place.x + template.element[i].x;
    int y = figure->place.y + template.element[i].y;

    field[y][x] = process_sign;
  }
}

/// @brief Хранит шаблоны разных типов фигур и их положений.
/// @param figure Параметры фигуры, которым соответствует один из шаблонов.
/// @return Необходимый шаблон.
Templates s21_CreateTemplates(FigureInfo *figure) {
  static const Templates templates[TYPE_COUNT][ROTATION_POSITION_COUNT] = {
      // I {x,y}
      {{{{-1, 0}, {1, 0}, {2, 0}}},
       {{{0, -1}, {0, 1}, {0, 2}}},
       {{{-2, 0}, {-1, 0}, {1, 0}}},
       {{{0, -2}, {0, -1}, {0, 1}}}},
      // L
      {{{{-1, -1}, {-1, 0}, {1, 0}}},
       {{{0, -1}, {1, -1}, {0, 1}}},
       {{{-1, 0}, {1, 0}, {1, 1}}},
       {{{0, -1}, {0, 1}, {-1, 1}}}},
      // J
      {{{{-1, 0}, {1, 0}, {1, -1}}},
       {{{0, -1}, {0, 1}, {1, 1}}},
       {{{-1, 0}, {-1, 1}, {1, 0}}},
       {{{-1, -1}, {0, -1}, {0, 1}}}},
      // O
      {{{{1, 0}, {0, 1}, {1, 1}}},
       {{{1, 0}, {0, 1}, {1, 1}}},
       {{{1, 0}, {0, 1}, {1, 1}}},
       {{{1, 0}, {0, 1}, {1, 1}}}},
      // S
      {{{{-1, 0}, {0, -1}, {1, -1}}},
       {{{0, -1}, {1, 0}, {1, 1}}},
       {{{1, 0}, {0, 1}, {-1, 1}}},
       {{{0, 1}, {-1, 0}, {-1, -1}}}},
      // T
      {{{{-1, 0}, {1, 0}, {0, -1}}},
       {{{0, -1}, {0, 1}, {1, 0}}},
       {{{1, 0}, {-1, 0}, {0, 1}}},
       {{{0, 1}, {0, -1}, {-1, 0}}}},
      // Z
      {{{{1, 0}, {0, -1}, {-1, -1}}},
       {{{0, 1}, {1, 0}, {1, -1}}},
       {{{-1, 0}, {0, 1}, {1, 1}}},
       {{{0, -1}, {-1, 0}, {-1, 1}}}}};
  return templates[figure->type][figure->rotation_position];
}

/// @brief Спавнит текущую и следующую фигуры в заданных положениях. Если
/// столкновение произошло, то меняет состояние игры на столкновение, если нет -
/// на движение.
/// @param info Информация об игре.
void s21_Spawn(TetrisInfo *info) {
  s21_SpawnFigure(&info->current_figure, FIELD_WIDTH);
  s21_SpawnFigure(&info->next_figure, NEXT_WIDTH);

  if (!s21_IsCollision(&info->game_info, &info->current_figure)) {
    s21_FigureProcess(info->game_info.field, &info->current_figure, kFigure);
    s21_FigureProcess(info->game_info.next, &info->next_figure, kFigure);
    info->game_status = kMoving;
  } else {
    info->game_status = kCollided;
  }
}

/// @brief Спавнит фигуру в заданном положении.
/// @param figure Фигура, которая будет заспавнена.
/// @param field_width Ширина поля.
void s21_SpawnFigure(FigureInfo *figure, int field_width) {
  figure->place.x = field_width / 2;
  if (((figure->type == kI && figure->rotation_position == kFirst) ||
       figure->type == kO) ||
      figure->rotation_position == kThird) {
    figure->place.y = START_ORDINATE_PLACE;
  } else if (figure->type == kI && figure->rotation_position == kForth) {
    figure->place.y = START_ORDINATE_PLACE + 2;
  } else {
    figure->place.y = START_ORDINATE_PLACE + 1;
  }
}

/// @brief Проверяет возможность движения. Если возможно, двигает
/// фигуру. По истечении таймера смещает фигуру вниз на одну клетку.
/// @param info Информация об игре.
void s21_Moving(TetrisInfo *info) {
  long long action_ms = s21_GetTimeInMillisec();
  if (info->action == Pause && info->hold) {
    info->game_info.pause = !info->game_info.pause;
  }

  if (info->action == Terminate && info->hold) {
    info->game_status = kGameOver;
  } else if (!info->game_info.pause) {
    if (((Left || Right) || (Down || Action)) && info->hold) {
      s21_MovementProcess(info);
    }

    if (info->game_status == kMoving &&
        ((action_ms - info->start_ms) >= 2000 - info->game_info.speed * 110)) {
      info->action = Down;
      s21_MovementProcess(info);
      info->start_ms = s21_GetTimeInMillisec();
    }
  }
}

/// @brief Осуществляет движение фигуры. В случае столкновения
/// меняет состояние на столкновение.
/// @param info Информация об игре.
void s21_MovementProcess(TetrisInfo *info) {
  s21_FigureProcess(info->game_info.field, &info->current_figure, kEmptySpace);
  switch (info->action) {
      // rotation
    case Action:
      info->current_figure.rotation_position =
          (info->current_figure.rotation_position + 1) %
          ROTATION_POSITION_COUNT;
      break;
    case Left:
      info->current_figure.place.x--;
      break;
    case Right:
      info->current_figure.place.x++;
      break;
    case Down:
      info->current_figure.place.y++;
      break;
    default:
      break;
  }

  if (!s21_IsCollision(&info->game_info, &info->current_figure)) {
    s21_FigureProcess(info->game_info.field, &info->current_figure, kFigure);
  } else {
    info->game_status = kCollided;
  }
}

/// @brief Определяет вид столкновения.
/// @param info Информация об игре.
/// @param figure Текущая фигура.
/// @return 0 - нет, 1 - наложение фигуры на границу/др. фигуру, 2 -
/// столкновение с нижней границей/фигурой, 3 - коснулась верхней границы.
int s21_IsCollision(GameInfo_t *info, FigureInfo *figure) {
  int collision = kNoCollision;
  Templates template = s21_CreateTemplates(figure);
  if (s21_OutOfBoundary(figure->place.x, figure->place.y, &template)) {
    collision = kOverlay;
  } else {
    if (info->field[figure->place.y][figure->place.x]) {
      collision = kOverlay;
    } else if (figure->place.y + 1 == FIELD_HEIGHT ||
               info->field[figure->place.y + 1][figure->place.x]) {
      collision = kBottomCollision;
    }

    if ((collision == kBottomCollision ||
         (collision == kOverlay && figure->place.x == FIELD_WIDTH / 2)) &&
        figure->place.y == 0) {
      collision = kTopCollision;
    }

    for (int i = 0; i < 3 && collision != kTopCollision; i++) {
      int x = figure->place.x + template.element[i].x;
      int y = figure->place.y + template.element[i].y;

      if (info->field[y][x]) {
        collision = kOverlay;
      } else if (collision != kOverlay &&
                 (y + 1 == FIELD_HEIGHT || info->field[y + 1][x])) {
        collision = kBottomCollision;
      }

      if ((collision == kBottomCollision ||
           (collision == kOverlay && figure->place.x == FIELD_WIDTH / 2)) &&
          y == 0) {
        collision = kTopCollision;
      }
    }
  }

  return collision;
}

/// @brief В зависимости от выявленного типа обрабатывает процесс
/// столкновения.
/// @param info Информация об игре.
void s21_CollisionProcess(TetrisInfo *info) {
  int collision = s21_IsCollision(&info->game_info, &info->current_figure);

  switch (collision) {
    case kOverlay:
      s21_Reposition(&info->current_figure, info->action);
      s21_FigureProcess(info->game_info.field, &info->current_figure, kFigure);
      info->game_status = kMoving;
      break;

    case kBottomCollision:
      s21_FigureProcess(info->game_info.field, &info->current_figure,
                        kBoundary);

      int deleted_rows = s21_DeleteFilledRows(&info->game_info);
      if (deleted_rows) {
        s21_Scoring(&info->game_info, deleted_rows);
        s21_LevelUp(&info->game_info);
      }

      s21_ChangeCurrentFigure(&info->current_figure, &info->next_figure);
      s21_FigureProcess(info->game_info.next, &info->next_figure, kEmptySpace);
      s21_CreateFigure(&info->next_figure);
      info->game_status = kSpawn;
      break;

    case kTopCollision:
      info->game_status = kGameOver;
      break;
  }
}

/// @brief Проверяет, вышла ли фигура за границы игрового поля.
/// @param x Абсцисса фигуры.
/// @param y Ордината фигуры.
/// @param template Шаблон для отрисовки элементов фигуры
/// относительно пивот-поинта.
/// @return Вышла/не вышла.
bool s21_OutOfBoundary(int x, int y, const Templates *template) {
  bool out_of_boundary = false;
  if (((x >= FIELD_WIDTH || x <= -1) ||
       (((x + template->element[0].x >= FIELD_WIDTH ||
          x + template->element[1].x >= FIELD_WIDTH) ||
         x + template->element[2].x >= FIELD_WIDTH) ||
        ((x + template->element[0].x <= -1 ||
          x + template->element[1].x <= -1) ||
         x + template->element[2].x <= -1))) ||
      ((y >= FIELD_HEIGHT || x <= -1) ||
       (((y + template->element[0].y >= FIELD_HEIGHT ||
          y + template->element[1].y >= FIELD_HEIGHT) ||
         y + template->element[2].y >= FIELD_HEIGHT) ||
        ((y + template->element[0].y <= -1 ||
          y + template->element[1].y <= -1) ||
         y + template->element[2].y <= -1)))) {
    out_of_boundary = true;
  }
  return out_of_boundary;
}

/// @brief Откатывает положение до предыдущего.
/// @param current_figure Фигура, которой управляет пользователь.
/// @param action Действие, которое совершил пользователь.
void s21_Reposition(FigureInfo *current_figure, UserAction_t action) {
  switch (action) {
    case Left:
      current_figure->place.x++;
      break;
    case Right:
      current_figure->place.x--;
      break;
    case Action:
      current_figure->rotation_position =
          (current_figure->rotation_position - 1) % ROTATION_POSITION_COUNT;
      break;
    default:
      break;
  }
}

/// @brief Следующая фигура становится текущей.
/// @param current_figure Фигура, которой управляет пользователь и которая
/// столкнулась с объектом.
/// @param next_figure Фигура, которая будет сгенерирована следующей в начале
/// игрового поля и на которую сменится управление.
void s21_ChangeCurrentFigure(FigureInfo *current_figure,
                             FigureInfo *next_figure) {
  current_figure->type = next_figure->type;
  current_figure->rotation_position = next_figure->rotation_position;
}

/// @brief Удаляет заполненные ряды.
/// @param info Информация об игре.
/// @return Количество удаленных рядов.
int s21_DeleteFilledRows(GameInfo_t *info) {
  int deleted_rows = 0;

  bool filled;
  for (int i = FIELD_HEIGHT - 1; i >= 0; i--) {
    filled = true;
    for (int j = 0; j < FIELD_WIDTH; j++) {
      if (info->field[i][j] == kEmptySpace) {
        filled = false;
        break;
      }
    }

    if (filled) {
      s21_DeleteRow(info, i);
      deleted_rows++;
      i++;
    }
  }

  return deleted_rows;
}

/// @brief Удаляет заполненный ряд.
/// @param info Информация об игре.
/// @param filled_row Номер заполненного ряда.
void s21_DeleteRow(GameInfo_t *info, int filled_row) {
  for (int row = filled_row; row > 0; row--) {
    for (int column = 0; column < FIELD_WIDTH; column++) {
      info->field[row][column] = info->field[row - 1][column];
    }
  }

  for (int column = 0; column < FIELD_WIDTH; column++) {
    info->field[0][column] = kEmptySpace;
  }
}

/// @brief В зависимости от заполненности рядов начисляет очки. Если
/// устанавливается новый рекорд, он записывается.
/// @param info Информация об игре.
/// @param filled_rows Количество заполненных рядов.
void s21_Scoring(GameInfo_t *info, int filled_rows) {
  switch (filled_rows) {
    case 1:
      info->score += 100;
      break;
    case 2:
      info->score += 300;
      break;
    case 3:
      info->score += 700;
      break;
    case 4:
      info->score += 1500;
      break;
  }

  if (info->high_score < info->score) {
    info->high_score = info->score;
    FILE *write_high_score = fopen("high_score.txt", "w");
    if (write_high_score) {
      char buffer[11] = {};
      sprintf(buffer, "%d", info->high_score);
      fputs(buffer, write_high_score);
      fclose(write_high_score);
    }
  }
}

/// @brief В зависимости от количества заработанных очков повышает
/// уровень (и, как следствие, увеличивает скорость).
/// @param info Информация об игре.
void s21_LevelUp(GameInfo_t *info) {
  if (info->level < 10) {
    info->level = info->score / 600 + 1;
    info->speed = info->level;
  }
}

/// @brief Завершает игру, обнуляя уровень и скорость. Переводит игру в
/// состояние старта.
/// @param info Информация об игре.
void s21_GameOver(TetrisInfo *info) {
  info->game_info.level = 0;
  info->game_info.speed = 0;
  info->game_status = kGameStart;
}