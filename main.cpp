#include <SFML/Graphics.hpp>
#include <time.h>
#include <string>
#include <fstream>
#include <cstdlib>

using namespace sf;

int N = 30, M = 20;
int size = 16;
int w = size * N;
int h = size * M;

int dir, num = 4, score = 0, highScore = 0;
float timer = 0, delay = 0.22;
bool gameOver = false;

struct Snake
{
    int x, y;
} s[100];

struct Fruit
{
    int x, y;
} f;

// Carrega o recorde salvo no arquivo
int loadHighScore()
{
    std::ifstream file("highscore.txt");
    int hs = 0;
    if (file >> hs) return hs;
    return 0;
}

// Salva o novo recorde no arquivo
void saveHighScore(int hs)
{
    std::ofstream file("highscore.txt");
    if (file.is_open()) file << hs;
}

void Tick()
{
    for (int i = num; i > 0; i--)
    {
        s[i].x = s[i - 1].x;
        s[i].y = s[i - 1].y;
    }

    if (dir == 0) s[0].y += 1;
    if (dir == 1) s[0].x -= 1;
    if (dir == 2) s[0].x += 1;
    if (dir == 3) s[0].y -= 1;

    // Ao comer a maçã
    if ((s[0].x == f.x) && (s[0].y == f.y))
    {
        system("powershell.exe -c '[console]::beep(880, 100)' >/dev/null 2>&1 &");
        num++;
        score += 10;
        if (score > highScore)
        {
            highScore = score;
            saveHighScore(highScore);
        }
        if (delay > 0.06) delay -= 0.005;
        f.x = rand() % N;
        f.y = rand() % M;
    }

    // Teletransporte nas bordas
    if (s[0].x >= N) s[0].x = 0;  if (s[0].x < 0) s[0].x = N - 1;
    if (s[0].y >= M) s[0].y = 0;  if (s[0].y < 0) s[0].y = M - 1;

    // Verifica colisão com o próprio corpo para ativar Game Over
    for (int i = 1; i < num; i++)
    {
        if (s[0].x == s[i].x && s[0].y == s[i].y && !gameOver)
        {
            system("powershell.exe -c '[console]::beep(220, 400)' >/dev/null 2>&1 &");
            gameOver = true;
        }
    }
}

int main()
{
    srand(time(0));
    highScore = loadHighScore();

    RenderWindow window(VideoMode(w, h), "Snake Game");
    window.setFramerateLimit(60);

    // Carrega as texturas
    Texture t1, t2, t3, t4;
    t1.loadFromFile("images/white.png");
    t2.loadFromFile("images/snake_green_blob_32.png");
    t3.loadFromFile("images/snake_green_head_32.png");
    t4.loadFromFile("images/apple_red.png");

    Sprite Sprite1(t1);
    Sprite1.setColor(Color::Black);
    Sprite SpriteBody(t2);
    Sprite SpriteHead(t3);
    Sprite SpriteApple(t4);

    // Ajusta escala de 32x32 para 16x16
    SpriteBody.setScale((float)size / t2.getSize().x, (float)size / t2.getSize().y);
    SpriteHead.setScale((float)size / t3.getSize().x, (float)size / t3.getSize().y);
    SpriteApple.setScale((float)size / t4.getSize().x, (float)size / t4.getSize().y);

    // Centraliza origem da cabeça para rotação correta
    SpriteHead.setOrigin(t3.getSize().x / 2.0f, t3.getSize().y / 2.0f);

    Clock clock;
    f.x = 10;
    f.y = 10;

    int lastScore = -1;
    bool lastGameOver = false;

    while (window.isOpen())
    {
        float time = clock.getElapsedTime().asSeconds();
        clock.restart();
        timer += time;

        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)
                window.close();
        }

        // Controles com bloqueio de meia-volta
        if (!gameOver)
        {
            if (Keyboard::isKeyPressed(Keyboard::Left) && dir != 2) dir = 1;
            if (Keyboard::isKeyPressed(Keyboard::Right) && dir != 1) dir = 2;
            if (Keyboard::isKeyPressed(Keyboard::Up) && dir != 0) dir = 3;
            if (Keyboard::isKeyPressed(Keyboard::Down) && dir != 3) dir = 0;
        }

        // Reiniciar o jogo com a tecla R
        if (Keyboard::isKeyPressed(Keyboard::R))
        {
            num = 4;
            score = 0;
            delay = 0.22;
            dir = 0;
            gameOver = false;
            for (int i = 0; i < 4; i++)
            {
                s[i].x = 0;
                s[i].y = 0;
            }
            f.x = rand() % N;
            f.y = rand() % M;
        }

        // Atualiza lógica do jogo
        if (!gameOver && timer > delay)
        {
            timer = 0;
            Tick();
        }

        window.clear();

        // Desenha o fundo preto
        for (int i = 0; i < N; i++)
            for (int j = 0; j < M; j++)
            {
                Sprite1.setPosition(i * size, j * size);
                window.draw(Sprite1);
            }

        // Atualiza o título sem piscar
        if (score != lastScore || gameOver != lastGameOver)
        {
            if (gameOver)
                window.setTitle("GAME OVER! Pts: " + std::to_string(score) + " | Rec: " + std::to_string(highScore) + " [R]");
            else
                window.setTitle("Snake Game | Pts: " + std::to_string(score) + " | Rec: " + std::to_string(highScore));

            lastScore = score;
            lastGameOver = gameOver;
        }

        // Muda a cor da cobrinha para vermelho no Game Over
        Color snakeColor = gameOver ? Color(255, 80, 80) : Color::White;
        SpriteBody.setColor(snakeColor);
        SpriteHead.setColor(snakeColor);

        // Desenha o corpo
        for (int i = 1; i < num; i++)
        {
            SpriteBody.setPosition(s[i].x * size, s[i].y * size);
            window.draw(SpriteBody);
        }

        // Desenha e gira a cabeça
        if (dir == 0) SpriteHead.setRotation(0);
        if (dir == 1) SpriteHead.setRotation(90);
        if (dir == 2) SpriteHead.setRotation(-90);
        if (dir == 3) SpriteHead.setRotation(180);
        SpriteHead.setPosition(s[0].x * size + size / 2.0f, s[0].y * size + size / 2.0f);
        window.draw(SpriteHead);

        // Desenha a maçã
        SpriteApple.setPosition(f.x * size, f.y * size);
        window.draw(SpriteApple);

        window.display();
    }

    return 0;
}
