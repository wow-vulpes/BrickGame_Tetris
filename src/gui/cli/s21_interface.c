/// @file

#include <ncurses.h>
#include <unistd.h>
#define KEY_SPACE 32

#define GAME_SCREEN_HEIGHT 26
#define GAME_SCREEN_WIDTH 44

#include "../../brick_game/tetris/s21_tetris.h"

/// @brief Отрисовывает границы игрового окна.
/// @param Игровое окно.
void s21_DrawBoundaries(WINDOW *screen) {
  werase(screen);
  box(screen, 0, 0);
}

/// @brief Выводит на экран вспомогательную надпись о том, как начать игру.
/// @param game_screen Игровое окно.
void s21_PrintIntro(WINDOW *game_screen) {
  s21_DrawBoundaries(game_screen);
  wattron(game_screen, A_BLINK);
  mvwprintw(game_screen, GAME_SCREEN_HEIGHT / 2, 10, "Press 'Enter' to start!");
  wattroff(game_screen, A_BLINK);
  wnoutrefresh(game_screen);
  doupdate();
}

/// @brief В зависимости от нажатой клавиши определяет действие пользователя.
/// @param key Нажатая клавиша.
/// @param action Действие пользователя.
void s21_DefineAction(int key, UserAction_t *action) {
  switch (key) {
    case 10:
      *action = Start;
      break;

    case KEY_DOWN:
      *action = Down;
      break;

    case KEY_LEFT:
      *action = Left;
      break;

    case KEY_RIGHT:
      *action = Right;
      break;

    case KEY_UP:
      *action = Up;
      break;

    case KEY_SPACE:
      *action = Action;
      break;

    case KEY_F(1):
      *action = Pause;
      break;

    case KEY_END:
      *action = Terminate;
      break;

    default:
      break;
  }
}

/// @brief Выводит на экран игровое поле.
/// @param field_screen Окно с игрой.
/// @param field Игровое поле.
/// @param height Высота игрового поля.
/// @param width Ширина игрового поля.
void s21_PrintField(WINDOW *field_screen, int **field, int height, int width) {
  s21_DrawBoundaries(field_screen);
  if (height == NEXT_HEIGHT) {
    wattron(field_screen, A_BLINK);
  }
  wattron(field_screen, COLOR_PAIR(1));

  char symbol;
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      switch (field[i][j]) {
        case kBoundary:
        case kFigure:
          symbol = '$';
          break;
        case kEmptySpace:
        default:
          symbol = ' ';
          break;
      }

      if (!j) {
        wmove(field_screen, i + 1, 1);
      }
      waddch(field_screen, symbol);
    }
  }

  wattroff(field_screen, COLOR_PAIR(1));
  if (height == NEXT_HEIGHT) {
    wattroff(field_screen, A_BLINK);
  }
}

/// @brief Выводит на экран клавиши управления, а также игровые параметры, такие
/// как уровень, скорость, счет и рекорд.
/// @param control Окно для управляющих символов и игровых параметров.
/// @param info Информация об игре.
void s21_PrintControl(WINDOW *control, GameInfo_t *info) {
  mvwprintw(control, 0, 0, "START    Enter");
  mvwprintw(control, 1, 0, "END      End");
  mvwprintw(control, 2, 0, "PAUSE    F1");

  mvwprintw(control, 4, 0, "level: %d", info->level);
  mvwprintw(control, 5, 0, "speed: %d", info->speed);
  mvwprintw(control, 6, 0, "score: %d", info->score);

  mvwprintw(control, 8, 0, "high score: %d", info->high_score);
}

/// @brief Отрисовывает игровой кадр.
/// @param game_screen Игровое окно.
/// @param game Окно с игровым процессом.
/// @param next Окно с последующей фигурой.
/// @param control Окно для управляющих символов и игровых параметров.
/// @param info Информация об игре.
void s21_PrintFrame(WINDOW *game_screen, WINDOW *game, WINDOW *next,
                    WINDOW *control, GameInfo_t *info) {
  s21_DrawBoundaries(game_screen);
  s21_PrintField(game, info->field, FIELD_HEIGHT, FIELD_WIDTH);
  s21_PrintField(next, info->next, NEXT_HEIGHT, NEXT_WIDTH);
  s21_PrintControl(control, info);

  wnoutrefresh(game_screen);
  wnoutrefresh(game);
  wnoutrefresh(next);
  wnoutrefresh(control);
  doupdate();
}

/// @brief Выводит на экран надпись о завершении игры, а также счет и рекорд.
/// @param game Окно с игровым процессом.
/// @param next Окно с последующей фигурой.
/// @param control Окно для управляющих символов и игровых параметров.
/// @param game_screen Игровое окно.
/// @param info Информация об игре.
void s21_PrintGameOver(WINDOW *game, WINDOW *next, WINDOW *control,
                       WINDOW *game_screen, GameInfo_t info) {
  werase(game);
  werase(next);
  werase(control);
  werase(game_screen);
  wrefresh(game);
  wrefresh(next);
  wrefresh(control);

  box(game_screen, 0, 0);
  wattron(game_screen, A_BOLD);
  wattron(game_screen, COLOR_PAIR(2));
  mvwprintw(game_screen, GAME_SCREEN_HEIGHT / 2, GAME_SCREEN_WIDTH / 2 - 6,
            "GAME OVER!");
  wattroff(game_screen, A_BOLD);
  wattroff(game_screen, COLOR_PAIR(2));
  mvwprintw(game_screen, GAME_SCREEN_HEIGHT / 2 + 2, GAME_SCREEN_WIDTH / 2 - 8,
            "YOUR SCORE IS %d.", info.score);

  mvwprintw(game_screen, GAME_SCREEN_HEIGHT - 2, GAME_SCREEN_WIDTH / 2 - 8,
            "HIGH SCORE IS %d.", info.high_score);
  wrefresh(game_screen);
  sleep(2);
}

/// @brief Инициализирует начальный экран с помощью библиотеки ncurses.
void s21_InitScreen() {
  initscr();
  curs_set(0);
  cbreak();
  noecho();
  nodelay(stdscr, true);
  keypad(stdscr, true);
  start_color();
  init_pair(1, COLOR_GREEN, COLOR_BLACK);
  init_pair(2, COLOR_RED, COLOR_BLACK);
}

/// @brief Осуществляет игровой процесс.
/// @param game_screen Игровое окно.
/// @param game Окно с игровым процессом.
/// @param next Окно с последующей фигурой.
/// @param control Окно для управляющих символов и игровых параметров.
void s21_Game(WINDOW *game_screen, WINDOW *game, WINDOW *next,
              WINDOW *control) {
  GameInfo_t info;
  UserAction_t action = Start;
  bool hold;

  int key;
  bool game_started = false;
  do {
    if (!game_started) {
      s21_PrintIntro(game_screen);
    }

    key = getch();
    hold = key == ERR ? false : true;

    if (hold) {
      s21_DefineAction(key, &action);
      if (action == Start) {
        game_started = true;
      }
    }

    if (game_started) {
      userInput(action, hold);
      info = updateCurrentState();

      if (info.level) {
        s21_PrintFrame(game_screen, game, next, control, &info);
      } else {
        game_started = false;
        s21_PrintGameOver(game, next, control, game_screen, info);
      }
    }
  } while (action != Terminate);
}

/// @brief Запуск игры, инициализация экрана.
void s21_LaunchGame() {
  s21_InitScreen();

  WINDOW *game_screen = newwin(GAME_SCREEN_HEIGHT, GAME_SCREEN_WIDTH, 0, 0);
  WINDOW *game = derwin(game_screen, FIELD_HEIGHT + 2, FIELD_WIDTH + 2, 2, 4);
  WINDOW *next =
      derwin(game_screen, NEXT_HEIGHT + 2, NEXT_WIDTH + 2, 2, FIELD_WIDTH + 8);
  WINDOW *control = derwin(game_screen, GAME_SCREEN_HEIGHT - (NEXT_HEIGHT + 5),
                           GAME_SCREEN_WIDTH - (FIELD_WIDTH + 8),
                           NEXT_HEIGHT + 5, FIELD_WIDTH + 8);

  if ((game_screen && game) && (next && control)) {
    if (s21_InitGame()) {
      s21_Game(game_screen, game, next, control);
      s21_EndGame();
    }
  }

  if (game) delwin(game);
  if (next) delwin(next);
  if (control) delwin(control);
  if (game_screen) delwin(game_screen);
  endwin();
}

int main() {
  s21_LaunchGame();
  return 0;
}
