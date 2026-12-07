#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <raylib.h>

const char *keys[4] = {
  "S",
  "P",
  "R",
  "L",
};

const char *labels[4] = {
  "Suspend",
  "Poweroff",
  "Reboot",
  "Log Out"
};

void suspend(void) {
#ifdef __linux__
  if (system("systemctl suspend") != 0)
    system("zzz");
#elif defined(__APPLE__)
  system("pmset sleepnow");
  // maybe add windows command?
#endif
}

void poweroff(void) {
#ifdef __linux__
  if (system("systemctl poweroff") != 0)
    system("shutdown -h now");
#elif defined(__APPLE__)
  system("sudo shutdown -h now");
#endif
}

void reboot(void) {
#ifdef __linux__
  if (system("systemctl reboot") != 0)
    system("shutdown -r now");
#elif defined(__APPLE__)
  system("sudo shutdown -r now");
#endif
}

void logout(void) {
#ifdef __APPLE__
  system("osascript -e 'tell application \"System Events\" to log out'");
#elif defined(__linux__)
  char *desktop = getenv("XDG_CURRENT_DESKTOP");

  if (desktop && strstr(desktop, "Hyprland"))
    system("hyprctl dispatch exit");

  else if (desktop && strstr(desktop, "sway"))
    system("swaymsg exit");

  else if (desktop && strstr(desktop, "GNOME"))
    system("gnome-session-quit --logout --no-prompt");

  else if (desktop && strstr(desktop, "KDE"))
    system("qdbus6 org.kde.Shutdown /Shutdown logout");
#endif
}

int main(void) {
  int screenWidth = 800, screenHeight = 400;
  SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT | FLAG_WINDOW_UNDECORATED);
  InitWindow(screenWidth, screenHeight, "shutto");

  while (!WindowShouldClose()) {
    // button position calculation
    Rectangle buttons[4];
    for (int i = 0; i < 4; i++) {
      buttons[i] = (Rectangle){
	GetScreenWidth() / 2 - 310 + i * 160,
	GetScreenHeight() / 2 - 30,
	140,
	70
      };
    }

    if (IsKeyPressed(KEY_F)) {
      ToggleFullscreen();
    }

    if (IsKeyPressed(KEY_Q) ||
	(IsKeyDown(KEY_LEFT_CONTROL) &&
	 (IsKeyPressed(KEY_G) || IsKeyPressed(KEY_C)))) {
      break;
    }

    switch (GetKeyPressed()) {
    case KEY_S: suspend(); CloseWindow(); break;
    case KEY_P: poweroff(); CloseWindow(); break;
    case KEY_R: reboot(); CloseWindow(); break;
    case KEY_L: logout(); CloseWindow(); break;
    }

    BeginDrawing();
    ClearBackground((Color){18, 18, 18, 255});

    DrawText("shutto!", 20, 20, 24, WHITE);

    Vector2 mouse = GetMousePosition();
    for (int i = 0; i < 4; i++) {
      bool hover = CheckCollisionPointRec(mouse, buttons[i]);

      DrawRectangleRec(buttons[i], hover ? (Color){ 14, 14, 14, 255 } : (Color){ 30, 30, 30, 255});
      DrawRectangleLinesEx(buttons[i], 2, WHITE);

      DrawText(keys[i],
	       buttons[i].x + (buttons[i].width - MeasureText(keys[i], 20)) / 2,
	       buttons[i].y + 16,
	       20, RED);

      DrawText(labels[i],
	       buttons[i].x + (buttons[i].width - MeasureText(labels[i], 20)) / 2,
	       buttons[i].y + 42,
	       20, WHITE);

      if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
	switch(i) {
	case 0:
	  suspend();
	  break;
	case 1:
	  poweroff();
	  break;
	case 2:
	  reboot();
	  break;
	case 3:
	  logout();
	  break;
	}

	CloseWindow();
      }
    }

    EndDrawing();
  }

  CloseWindow();
  return 0;
}
