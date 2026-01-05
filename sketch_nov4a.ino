#include <Mouse.h>
#include <Keyboard.h>
#include <math.h>

unsigned long nextSessionAt = 0;

long randomRangeSigned(int minAbs, int maxAbs) {
  long mag = random(minAbs, maxAbs + 1);
  return (random(0, 2) == 0) ? -mag : mag;
}

void setup() {
  Mouse.begin();
  Keyboard.begin();
  randomSeed(analogRead(0));
  nextSessionAt = millis() + random(3000, 8000);  // 最初の待ち時間
}

void loop() {
  unsigned long now = millis();

  if ((long)(now - nextSessionAt) >= 0) {
    doHumanLikeSession();                           // 1セッションで何回か動く/スクロール/キー押し
    nextSessionAt = millis() + random(7000, 25000); // 次のセッションまで 7〜25 秒
  }

  delay(5);
}

// 1セッション = 1〜3 回の「人っぽい操作」のまとまり
void doHumanLikeSession() {
  int actionsInSession = random(1, 4); // 1〜3回

  for (int i = 0; i < actionsInSession; i++) {
    int r = random(0, 100);

    if (r < 20) {
      // 20%: スクロールだけ
      humanScrollSequence();
    } else {
      // 80%: マウス移動
      doHumanLikeMove();

      // 移動のあと 30% くらいの確率でスクロールも挟む
      if (random(0, 100) < 30) {
        humanScrollSequence();
      }
    }

    // このタイミングで「たまーに」キーを押す（約10%）
    if (random(0, 100) < 10) {
      humanKeyTap();
    }

    // 次のアクションまでの小休止
    if (i != actionsInSession - 1) {
      delay(random(50, 800)); // 0.05〜0.8秒
    }
  }
}

// 動きの種類を決める（移動系）
void doHumanLikeMove() {
  int r = random(0, 100);

  if (r < 25) {
    // 25%: その場でちょっとモゾモゾ
    microJiggle();
  } else if (r < 75) {
    // 50%: 中くらいの移動
    long dx = randomRangeSigned(80, 220);   // 横 80〜220px
    long dy = randomRangeSigned(40, 140);   // 縦 40〜140px
    smoothMove(dx, dy);
  } else {
    // 25%: 大きめにスッと移動
    long dx = randomRangeSigned(250, 500);  // 横 250〜500px
    long dy = randomRangeSigned(150, 300);  // 縦 150〜300px
    smoothMove(dx, dy);
  }
}

// その場で細かく揺れる
void microJiggle() {
  int moves = random(4, 12);

  for (int i = 0; i < moves; i++) {
    int dx = random(-3, 4);    // -3〜+3
    int dy = random(-3, 4);
    Mouse.move(dx, dy, 0);
    delay(random(20, 60));     // 20〜60ms ごと
  }
}

// スーッとドラッグするイメージの滑らかな移動
void smoothMove(long totalDx, long totalDy) {
  int steps = random(10, 35);  // 何ステップで目的地まで行くか
  float curx = 0;
  float cury = 0;

  for (int i = 0; i < steps; i++) {
    float t = (float)(i + 1) / steps;              // 0→1
    float ease = 0.5 - cos(t * 3.14159) * 0.5;     // 加速→減速のイージング

    float targetx = totalDx * ease;
    float targety = totalDy * ease;

    int movex = (int)round(targetx - curx);
    int movey = (int)round(targety - cury);

    if (movex != 0 || movey != 0) {
      Mouse.move(movex, movey, 0);
      curx += movex;
      cury += movey;
    }

    // たまに手ブレっぽい小さな揺れ
    if (random(0, 100) < 15) {
      int jx = random(-2, 3);  // -2〜+2
      int jy = random(-2, 3);
      Mouse.move(jx, jy, 0);
      curx += jx;
      cury += jy;
    }

    delay(random(8, 25)); // 速さ（数値小さいほどスピード速い）
  }

  // 最後に 0〜2 回くらい小さいゆらぎ
  int tailJiggles = random(0, 3);
  for (int i = 0; i < tailJiggles; i++) {
    int dx = random(-2, 3);
    int dy = random(-2, 3);
    Mouse.move(dx, dy, 0);
    delay(random(20, 50));
  }
}

// ホイールをクルクルする動き
void humanScrollSequence() {
  // 上スクロール or 下スクロールをランダムに決定
  int dir = (random(0, 2) == 0) ? -1 : 1;  // -1: 上, +1: 下（OS設定によって逆転する場合あり）

  int bursts = random(1, 4);  // 1〜3回くらい指でクイッと回す

  for (int b = 0; b < bursts; b++) {
    int ticks = random(1, 6); // 1〜5ステップ分ホイールを回す

    for (int t = 0; t < ticks; t++) {
      Mouse.move(0, 0, dir);  // 第3引数がスクロール
      delay(random(15, 35));
    }

    // ちょっとだけ「読み込む間」
    delay(random(120, 320));
  }

  // スクロール中に手が少し動く感じ
  if (random(0, 100) < 60) {
    int jiggles = random(1, 4);
    for (int i = 0; i < jiggles; i++) {
      int dx = random(-2, 3);
      int dy = random(-2, 3);
      Mouse.move(dx, dy, 0);
      delay(random(20, 60));
    }
  }
}

// キーを「トンッ」と1回押す
void tapKey(uint8_t keycode) {
  Keyboard.press(keycode);
  delay(random(40, 150));
  Keyboard.release(keycode);
}

// ESC / 矢印 / Shift / Ctrl のどれかをランダムに押す
void humanKeyTap() {
  int r = random(0, 100);

  if (r < 25) {
    // 25%: ESC
    tapKey(KEY_ESC);
  } else if (r < 65) {
    // 40%: 矢印キー（上下左右ランダム）
    const uint8_t arrows[4] = {
      KEY_UP_ARROW,
      KEY_DOWN_ARROW,
      KEY_LEFT_ARROW,
      KEY_RIGHT_ARROW
    };
    tapKey(arrows[random(0, 4)]);
  } else if (r < 85) {
    // 20%: Shift
    tapKey(KEY_LEFT_SHIFT);
  } else {
    // 15%: Ctrl
    tapKey(KEY_LEFT_CTRL);
  }

  // 人が「押したあとちょっと止まる」感じ
  delay(random(50, 250));
}
