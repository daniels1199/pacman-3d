#include <GL/glut.h>
#include <ctime>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <iostream>

// Configurações da Janela
int larguraJanela = 800;
int alturaJanela = 600;

// Posição do Jogador (Câmera)
float posX = 2.0f, posY = 1.0f, posZ = 2.0f;
// Direção do Olhar (Vetor Forward)
float dirX = 0.0f, dirY = 0.0f, dirZ = -1.0f;
// Ângulos de Rotação da Câmera (Mouse)
float anguloHorizontal = 0.0f;
float anguloVertical = 0.0f;

// Estado do Teclado (Suporta todas as teclas ASCII)
bool teclas[256] = { false };

// Sensibilidade e Velocidade
float sensibilidadeMouse = 0.1f;
float velocidademovimento = 0.1f;

// Flag crucial para QUEBRAR o loop infinito do glutWarpPointer
bool ignorarProximoMovimento = false;

// Estrutura para os Projéteis
/*struct Projetil {
    float x, y, z;
    float dx, dy, dz;
    float vida;
};
std::vector<Projetil> tiros;*/

int pontuacao = 0;

float velocidadeInimigo = 0.05f;
bool jogoAcabou = false;
int vidasJogador = 5;

enum TipoFantasma {BLINKY, PINKY, INKY, CLYDE};

struct Alvo {
    float x, y, z;      // Posição central
    float tamanho;      // Tamanho do cubo
    float r, g, b;      // Cor
    bool ativo;         // Se falso, o cubo foi destruído
    float origemX;
    float origemZ;
    int tempoRespawn; // Tempo restante para renascer (em frames)
    TipoFantasma tipo; // Tipo do fantasma (Blinky, Pinky, Inky, Clyde)
};
std::vector<Alvo> inimigos;

// Estrutura para as pílulas do Pac-Man
struct Pilula {
    float x, z;
    bool ativa;
};
std::vector<Pilula> pilulas;

struct PowerPill {
    float x, z;
    bool ativa;
};
std::vector<PowerPill> powerPills;

bool modoPoderAtivo = false;
int tempoPoderRestante = 0; // Controlado em frames (60 frames = 1 segundo)

int totalPilulas = 0;
bool jogoVencido = false;


// Definições do Labirinto (1 = Parede, 0 = Caminho)
const int MAPA_ALTURA = 21;     
const int MAPA_LARGURA = 21;

int mapa[21][21] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}, // 0
    {1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1}, // 1
    {1,0,1,1,1,0,1,1,1,0,1,0,1,1,1,0,1,1,1,0,1}, // 2
    {1,0,1,1,1,0,1,1,1,0,1,0,1,1,1,0,1,1,1,0,1}, // 3
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1}, // 4
    {1,0,1,1,1,0,1,0,1,1,1,1,1,0,1,0,1,1,1,0,1}, // 5
    {1,0,0,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,0,0,1}, // 6
    {1,1,1,1,1,0,1,1,1,0,1,0,1,1,1,0,1,1,1,1,1}, // 7
    {1,1,1,1,1,0,1,0,0,0,0,0,0,0,1,0,1,1,1,1,1}, // 8
    {1,1,1,1,1,0,1,0,1,1,0,1,1,0,1,0,1,1,1,1,1}, // 9   
    {0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0}, // 10 
    {1,1,1,1,1,0,1,0,1,1,1,1,1,0,1,0,1,1,1,1,1}, // 11 
    {1,1,1,1,1,0,1,0,0,0,0,0,0,0,1,0,1,1,1,1,1}, // 12
    {1,1,1,1,1,0,1,0,1,1,1,1,1,0,1,0,1,1,1,1,1}, // 13
    {1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1}, // 14
    {1,0,1,1,1,0,1,1,1,0,1,0,1,1,1,0,1,1,1,0,1}, // 15
    {1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1}, // 16
    {1,1,1,0,1,0,1,0,1,1,1,1,1,0,1,0,1,0,1,1,1}, // 17
    {1,0,0,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,0,0,1}, // 18
    {1,0,1,1,1,1,1,1,1,0,1,0,1,1,1,1,1,1,1,0,1}, // 19
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}  // 20
};

float tamanhoBloco = 2.0f; // Tamanho de cada bloco de parede

void resetarJogo() {
    // 1. Redefinir variáveis de estado do jogo
    jogoAcabou = false;
    jogoVencido = false;
    vidasJogador = 5;
    pontuacao = 0;
    modoPoderAtivo = false;
    tempoPoderRestante = 0;
    totalPilulas = 0;

    // 2. Reposicionar o Jogador (Câmera) e reiniciar o olhar para o corredor
    posX = 10.0f * tamanhoBloco; 
    posY = 1.0f; 
    posZ = 16.0f * tamanhoBloco;
    anguloHorizontal = 0.0f; // 0.0f para olhar para o corredor da direita
    anguloVertical = 0.0f;

    // Força o recálculo do vetor de direção inicial
    float radH = anguloHorizontal * M_PI / 180.0f;
    float radV = anguloVertical * M_PI / 180.0f;
    dirX = cos(radV) * cos(radH);
    dirY = sin(radV);
    dirZ = cos(radV) * sin(radH);

    // 3. Limpar todos os vetores dinâmicos
    inimigos.clear();
    pilulas.clear();
    powerPills.clear();

    // 4. Recriar os inimigos com suas posições iniciais e cores// Blinky (Vermelho)
    Alvo blinky = { 
        10.0f * tamanhoBloco, 1.0f, 9.0f * tamanhoBloco, 
        0.5f, 1.0f, 0.0f, 0.0f, true, 
        10.0f * tamanhoBloco, 9.0f * tamanhoBloco, 0, BLINKY 
    };

    // Pinky (Rosa)
    Alvo pinky = { 
        9.0f * tamanhoBloco, 1.0f, 10.0f * tamanhoBloco, 
        0.5f, 1.0f, 0.7f, 0.8f, true, 
        9.0f * tamanhoBloco, 10.0f * tamanhoBloco, 0, PINKY 
    };

    // Inky (Ciano)
    Alvo inky = { 
        11.0f * tamanhoBloco, 1.0f, 10.0f * tamanhoBloco, 
        0.5f, 0.0f, 1.0f, 1.0f, true, 
        5.0f * tamanhoBloco, 5.0f * tamanhoBloco, 0, INKY 
    };

    // Clyde (Laranja) 
    Alvo clyde = { 
        12.0f * tamanhoBloco, 1.0f, 10.0f * tamanhoBloco, 
        0.5f, 1.0f, 0.5f, 0.0f, true, 
        12.0f * tamanhoBloco, 10.0f * tamanhoBloco, 0, CLYDE   
    };


    inimigos.push_back(blinky);
    inimigos.push_back(clyde);
    inimigos.push_back(pinky);
    inimigos.push_back(inky);

    // 5. Recriar as pílulas normais nos caminhos livres
    for (int r = 0; r < MAPA_ALTURA; r++) {
        for (int c = 0; c < MAPA_LARGURA; c++) {

            // FILTRO DE SEGURANÇA: Impede pílulas na "Casa dos Fantasmas"
            if (r >= 9 && r <= 12 && c >= 8 && c <= 12) {
                continue; 
            }

            if (mapa[r][c] == 0) {
                float xPilula = (float)c * tamanhoBloco;
                float zPilula = (float)r * tamanhoBloco;
                
                // 1. Verifica primeiro a distância para o jogador
                bool longeDoJogador = (fabs(xPilula - posX) > 0.5f || fabs(zPilula - posZ) > 0.5f);
                
                // 2. Verifica a distância para os inimigos dinamicamente (seguro contra vetores vazios)
                bool longeDosInimigos = true;
                for (size_t j = 0; j < inimigos.size(); j++) {
                    if (fabs(xPilula - inimigos[j].x) <= 0.5f && fabs(zPilula - inimigos[j].z) <= 0.5f) {
                        longeDosInimigos = false; // Tem um fantasma aqui ou muito perto
                        break;
                    }
                }

                // Só cria a pílula se estiver longe do jogador e de TODOS os fantasmas ativos
                if (longeDoJogador && longeDosInimigos) {
                    Pilula p = { xPilula, zPilula, true };
                    pilulas.push_back(p);
                    totalPilulas++;
                }
            }
        }
    }


    // 6. Recriar as 4 Power Pills
    PowerPill p1 = { 1.0f * tamanhoBloco, 1.0f * tamanhoBloco, true };
    PowerPill p2 = { 19.0f * tamanhoBloco, 1.0f * tamanhoBloco, true };
    PowerPill p3 = { 1.0f * tamanhoBloco, 19.0f * tamanhoBloco, true };
    PowerPill p4 = { 19.0f * tamanhoBloco, 19.0f * tamanhoBloco, true };
    powerPills.push_back(p1);
    powerPills.push_back(p2);
    powerPills.push_back(p3);
    powerPills.push_back(p4);

    // Solicita ao GLUT para redesenhar a tela imediatamente
    glutPostRedisplay();
}


// Inicialização do Ambiente OpenGL
void inicializar() {
    glEnable(GL_DEPTH_TEST); // Ativa o buffer de profundidade (3D real)
    glClearColor(0.2f, 0.2f, 0.2f, 1.0f); // Cor do céu (azul claro)
    glutSetCursor(GLUT_CURSOR_NONE); // Esconde a seta do mouse
    
    resetarJogo(); // Configura o estado inicial do jogo

}

void desenharTexto(std::string texto, float x, float y) {
    glRasterPos2f(x, y); // Define onde o texto vai começar (em pixels)
    for (size_t i = 0; i != texto.size(); i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, texto[i]);
    }
}

void desenharMinimapa() {
    // 1. Configura a janela de visualização do radar no canto superior direito
    glViewport(larguraJanela - 160, alturaJanela - 160, 150, 150);

    // CORREÇÃO CRÍTICA: Limpa o buffer de profundidade especificamente nesta região
    // Isso impede que o cenário 3D de fundo "engula" os desenhos planos do radar
    glClear(GL_DEPTH_BUFFER_BIT);

    // Salva o estado dos atributos gráficos do ambiente 3D de forma segura
    glPushAttrib(GL_LIGHTING_BIT | GL_TEXTURE_BIT | GL_DEPTH_BUFFER_BIT); 
    
    // Desativa a iluminação e ativa o teste de profundidade localmente para o desenho plano
    glDisable(GL_LIGHTING); 
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_ALWAYS); // Garante que tudo desenhado aqui fique sempre visível na frente

    // 2. Muda para projeção ortogonal 2D
    glMatrixMode(GL_PROJECTION);
    glPushMatrix(); 
    glLoadIdentity();
    glOrtho(-tamanhoBloco, 21.0f * tamanhoBloco, -tamanhoBloco, 21.0f * tamanhoBloco, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // Fundo do Mini-mapa (Cinza escuro translúcido)
    glColor4f(0.1f, 0.1f, 0.1f, 0.7f);
    glBegin(GL_QUADS);
        glVertex2f(-tamanhoBloco, -tamanhoBloco);
        glVertex2f(21.0f * tamanhoBloco, -tamanhoBloco);
        glVertex2f(21.0f * tamanhoBloco, 21.0f * tamanhoBloco);
        glVertex2f(-tamanhoBloco, 21.0f * tamanhoBloco);
    glEnd();

    // --- DESENHAR AS PAREDES DO LABIRINTO (Linhas Azuis) ---
    glColor3f(0.0f, 0.0f, 1.0f); // Azul Pac-man
    glLineWidth(2.0f);
    for (int r = 0; r < 21; r++) {
        for (int c = 0; c < 21; c++) {
            if (mapa[r][c] == 1) {
                float x = c * tamanhoBloco;
                float z = r * tamanhoBloco;
                glBegin(GL_QUADS);
                    glVertex2f(x, z);
                    glVertex2f(x + tamanhoBloco, z);
                    glVertex2f(x + tamanhoBloco, z + tamanhoBloco);
                    glVertex2f(x, z + tamanhoBloco);
                glEnd();
            }
        }
    }

    // --- DESENHAR PÍLULAS COMUNS (Pontinhos Amarelos Pequenos) ---
    glColor3f(1.0f, 1.0f, 0.0f); 
    glPointSize(3.0f);
    glBegin(GL_POINTS);
    for (size_t i = 0; i < pilulas.size(); i++) {
        if (pilulas[i].ativa) {
            glVertex2f(pilulas[i].x, pilulas[i].z);
        }
    }
    glEnd();

    // --- DESENHAR POWER PILLS (Pontos Amarelos Grandes) ---
    glPointSize(7.0f);
    glBegin(GL_POINTS);
    for (size_t i = 0; i < powerPills.size(); i++) {
        if (powerPills[i].ativa) {
            glVertex2f(powerPills[i].x, powerPills[i].z);
        }
    }
    glEnd();

    // --- DESENHAR OS FANTASMAS ---
    for (size_t j = 0; j < inimigos.size(); j++) {
        if (inimigos[j].tempoRespawn == 0) {
            if (modoPoderAtivo) {
                glColor3f(0.1f, 0.1f, 0.8f);
            } else {
                glColor3f(inimigos[j].r, inimigos[j].g, inimigos[j].b); 
            }
            float metade = inimigos[j].tamanho * 0.8f; 
            glBegin(GL_QUADS);
                glVertex2f(inimigos[j].x - metade, inimigos[j].z - metade);
                glVertex2f(inimigos[j].x + metade, inimigos[j].z - metade);
                glVertex2f(inimigos[j].x + metade, inimigos[j].z + metade);
                glVertex2f(inimigos[j].x - metade, inimigos[j].z + metade);
            glEnd();
        }
    }

    // --- DESENHAR O JOGADOR (Triângulo Branco) ---
    glColor3f(1.0f, 1.0f, 0.0f); 
    float tamJogador = tamanhoBloco * 0.99f;
    float dirX_radar = cos(anguloHorizontal * M_PI / 180.0f);
    float dirZ_radar = sin(anguloHorizontal * M_PI / 180.0f);

    glBegin(GL_TRIANGLES);
        glVertex2f(posX + dirX_radar * tamJogador, posZ + dirZ_radar * tamJogador);
        glVertex2f(posX - dirZ_radar * (tamJogador * 0.6f), posZ + dirX_radar * (tamJogador * 0.6f));
        glVertex2f(posX + dirZ_radar * (tamJogador * 0.6f), posZ - dirX_radar * (tamJogador * 0.6f));
    glEnd();

    // Restaura as matrizes de transformações 3D anteriores
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();

    // Restaura o estado original de luzes e profundidade do cenário 3D automaticamente
    glPopAttrib(); 

    // Restaura o Viewport de tela cheia padrão para o início do próximo frame
    glViewport(0, 0, larguraJanela, alturaJanela);
    glMatrixMode(GL_MODELVIEW); 
}


// Renderiza o Cenário e Elementos Visualizados
void renderizarCena() {
   // 1. Força a tela cheia para o jogo 3D principal
    glViewport(0, 0, larguraJanela, alturaJanela);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    // 2. CORREÇÃO CRÍTICA: Restaura a Projeção Perspectiva 3D (Copiado da sua função redimensionar)
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (double)larguraJanela / (double)alturaJanela, 0.1, 100.0);
    
    // 3. Muda de volta para o modo de modelos e reativa recursos de profundidade
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glEnable(GL_DEPTH_TEST); 

    // Configura a Câmera em Primeira Pessoa (FPS)
    gluLookAt(posX, posY, posZ, 
              posX + dirX, posY + dirY, posZ + dirZ, 
              0.0f, 1.0f, 0.0f);

    // 1. RENDEREZAR LABIRINTO (Paredes e Chão)
    for (int r = 0; r != MAPA_ALTURA; r++) {
        for (int c = 0; c != MAPA_LARGURA; c++) {
            // Calcula a posição do bloco no espaço 3D
            float xBloco = (float)c * tamanhoBloco;
            float zBloco = (float)r * tamanhoBloco;

            if (mapa[r][c] == 1) {
                // Desenha a Parede (Cubo de Altura Estendida)
                glColor3f(0.0f, 0.0f, 0.6f); // Cor azul escura para as paredes
                glPushMatrix();
                // Centraliza o bloco na altura correta (Y=1.0f para um cubo de tamanho 2.0f)
                glTranslatef(xBloco, 1.0f, zBloco); 
                glutSolidCube(tamanhoBloco);
                glPopMatrix();
            } else {
                // Desenha o Piso nos caminhos livres
                if ((r + c) % 2 == 0) glColor3f(0.7f, 0.7f, 0.7f);
                else glColor3f(0.5f, 0.5f, 0.5f);

                glBegin(GL_QUADS);
                glVertex3f(xBloco - 1.0f, 0.0f, zBloco - 1.0f);
                glVertex3f(xBloco + 1.0f, 0.0f, zBloco - 1.0f);
                glVertex3f(xBloco + 1.0f, 0.0f, zBloco + 1.0f);
                glVertex3f(xBloco - 1.0f, 0.0f, zBloco + 1.0f);
                glEnd();
            }
        }
    }


    // 2. DESENHAR ALVOS DINÂMICOS (Fantasmas mudam de cor se o poder estiver ativo)
    for (size_t j = 0; j != inimigos.size(); j++) {
        if (inimigos[j].ativo == true) {
            if (modoPoderAtivo == true) {
                glColor3f(0.3f, 0.3f, 1.0f); // Azul de fantasma assustado
            } else {
                glColor3f(inimigos[j].r, inimigos[j].g, inimigos[j].b); // Cor original
            }
            glPushMatrix();
            glTranslatef(inimigos[j].x, inimigos[j].y, inimigos[j].z);
            glutSolidCube(inimigos[j].tamanho);
            glPopMatrix();
        }
    }


    /* 3. DESENHAR PROJÉTEIS
    glColor3f(1.0f, 1.0f, 0.0f);
    for (size_t i = 0; i < tiros.size(); i++) {
        glPushMatrix();
        glTranslatef(tiros[i].x, tiros[i].y, tiros[i].z);
        glutSolidSphere(0.1f, 8, 8);
        glPopMatrix();
    }*/

    // --- DESENHAR POWER PILLS (Grandes Esferas Vermelhas/Amarelas) ---
    glColor3f(1.0f, 0.5f, 0.0f); // Laranja brilhante
    for (size_t i = 0; i != powerPills.size(); i++) {
        if (powerPills[i].ativa == true) {
            glPushMatrix();
            glTranslatef(powerPills[i].x, 0.5f, powerPills[i].z);
            glutSolidSphere(0.35f, 12, 12); // Bem maior que a pílula comum
            glPopMatrix();
        }
    }


    // --- DESENHAR PÍLULAS DO PAC-MAN ---
    glColor3f(1.0f, 1.0f, 0.0f); // Amarelo clássico
    for (size_t i = 0; i != pilulas.size(); i++) {
        if (pilulas[i].ativa == true) {
            glPushMatrix();
            // Flutua levemente no eixo Y (altura de 0.5)
            glTranslatef(pilulas[i].x, 0.5f, pilulas[i].z); 
            glutSolidSphere(0.15f, 8, 8); // Pequena esfera amarela
            glPopMatrix();
        }
    }


    // --- DESENHAR HUD DE PONTUAÇÃO E ESTADO ---
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, larguraJanela, 0, alturaJanela);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);

    /*glColor3f(1.0f, 0.0f, 0.0f); // Vermelho
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f((float)larguraJanela / 2.0f - 10.0f, (float)alturaJanela / 2.0f);
        glVertex2f((float)larguraJanela / 2.0f + 10.0f, (float)alturaJanela / 2.0f);
        glVertex2f((float)larguraJanela / 2.0f, (float)alturaJanela / 2.0f - 10.0f);
        glVertex2f((float)larguraJanela / 2.0f, (float)alturaJanela / 2.0f + 10.0f);
    glEnd();*/

        // --- CÓDIGO DO HUD DE PONTUAÇÃO ---
    glColor3f(1.0f, 1.0f, 1.0f); // Texto branco
    
    // Monta a string do placar usando std::string tradicional
    std::string stringPlacar = "Points: " + std::to_string(pontuacao);
    
    // Desenha o texto perto do topo esquerdo (X=20, Y=Altura da Janela - 40)
    desenharTexto(stringPlacar, 20.0f, (float)alturaJanela - 40.0f);

    std::string stringVidas = "Life: ";
    for (int v = 0; v != vidasJogador; v++) {
        stringVidas = stringVidas + "X "; // Exibe "X X X" para representar as vidas
    }
    
    // Se estiver com pouca vida, pisca o texto em vermelho
    if (vidasJogador < 3) {
        glColor3f(1.0f, 0.2f, 0.2f);
    }
    else {
        glColor3f(0.2f, 1.0f, 0.2f); // Verde se estiver saudável
    }
    desenharTexto(stringVidas, 20.0f, (float)alturaJanela - 70.0f);

    // Alerta do Modo Poder ativo na tela
    if (modoPoderAtivo == true) {
        glColor3f(1.0f, 1.0f, 0.2f);
        std::string stringPoder = "HUNT MODE ACTIVATED! (" + std::to_string(tempoPoderRestante / 60) + "s)";
        desenharTexto(stringPoder, 20.0f, (float)alturaJanela - 100.0f);
    }

    // ----------------------------------

    // --- MENSAGEM DE VITÓRIA ---
    if (jogoVencido == true) {
        glColor3f(0.0f, 1.0f, 0.0f); // Texto verde
        float posCentroX = (float)larguraJanela / 2.0f - 80.0f;
        float posCentroY = (float)alturaJanela / 2.0f + 40.0f;
        
        desenharTexto("YOU WIN!", posCentroX, posCentroY);
        desenharTexto("Press ESC to Exit", posCentroX - 30.0f, posCentroY - 30.0f);
        desenharTexto("or R to Restart", posCentroX - 15.0f, posCentroY - 60.0f);
    }


        // --- MENSAGEM DE GAME OVER ---
    if (jogoAcabou == true) {
        glColor3f(1.0f, 0.0f, 0.0f); // Texto vermelho bem chamativo
        
        float posCentroX = (float)larguraJanela / 2.0f - 60.0f;
        float posCentroY = (float)alturaJanela / 2.0f + 40.0f;
        
        desenharTexto("GAME OVER", posCentroX, posCentroY);
        desenharTexto("Press ESC to Exit", posCentroX - 15.0f, posCentroY - 30.0f);
        desenharTexto("or R to Restart", posCentroX, posCentroY - 60.0f);
    }

    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();

    desenharMinimapa(); // Chama a função para desenhar o mini-mapa no canto superior direito

    glFlush();
    glutSwapBuffers();
}

// Controle do Mouse para Rotação da Câmera (Mouse Look)
void gerenciarMovimentoMouse(int x, int y) {
    if (ignorarProximoMovimento) {
        ignorarProximoMovimento = false;
        return;
    }

    int centroX = larguraJanela / 2;
    int centroY = alturaJanela / 2;

    if (x == centroX && y == centroY) return;

    float deltaX = (float)(x - centroX) * sensibilidadeMouse;
    float deltaY = (float)(centroY - y) * sensibilidadeMouse; 

    anguloHorizontal += deltaX;
    anguloVertical += deltaY;

    // Travas escritas com aspas simples para proteger contra bugs de envio
    if (anguloVertical > 89.0f) { anguloVertical = 89.0f; }
    if (anguloVertical < -89.0f) { anguloVertical = -89.0f; }

    float radH = anguloHorizontal * M_PI / 180.0f;
    float radV = anguloVertical * M_PI / 180.0f;

    dirX = cos(radV) * cos(radH);
    dirY = sin(radV);
    dirZ = cos(radV) * sin(radH);

    ignorarProximoMovimento = true;
    glutWarpPointer(centroX, centroY);
}

// Função auxiliar para checar se uma coordenada X, Z colide com alguma parede do labirinto
bool checarColisaoComParedes(float testX, float testZ, float raioCorpo) {
    for (int r = 0; r != MAPA_ALTURA; r++) {
        for (int c = 0; c != MAPA_LARGURA; c++) {
            if (mapa[r][c] == 1) {
                float xBloco = (float)c * tamanhoBloco;
                float zBloco = (float)r * tamanhoBloco;
                float metade = tamanhoBloco / 2.0f;

                // Limites da caixa da parede
                float minX = xBloco - metade;
                float maxX = xBloco + metade;
                float minZ = zBloco - metade;
                float maxZ = zBloco + metade;

                // Verifica se o corpo (com seu raio de colisão) invadiu o bloco
                if (testX + raioCorpo > minX && testX - raioCorpo < maxX) {
                    if (testZ + raioCorpo > minZ && testZ - raioCorpo < maxZ) {
                        return true; // Colidiu!
                    }
                }
            }
        }
    }
    return false; // Caminho livre
}


// Função auxiliar para fazer o fantasma renascer em local aberto
void respawnInimigo(size_t index) {          
    if(index >= inimigos.size()) return; // Verifica se o índice é válido
    inimigos[index].x = inimigos[index].origemX;
    inimigos[index].z = inimigos[index].origemZ;
    inimigos[index].ativo = false;
    inimigos[index].tempoRespawn = 180; // Define o tempo de respawn em frames (3 segundos a 60 FPS)
     // Reinicia o tempo de respawn

}

// Lógica de Atualização com Power Pills e Estado de Fuga dos Fantasmas
void atualizarJogo(int valor) {
    if (jogoAcabou == true || jogoVencido == true) {
        glutPostRedisplay();
        glutTimerFunc(16, atualizarJogo, 0);
        return;
    }

    // --- GERENCIADOR DO TIMER DO PODER ---
    if (modoPoderAtivo == true) {
        tempoPoderRestante = tempoPoderRestante - 1;
        if (tempoPoderRestante <= 0) {
            modoPoderAtivo = false;
        }
    }

    float radH = anguloHorizontal * M_PI / 180.0f;
    float moveX = cos(radH) * velocidademovimento;
    float moveZ = sin(radH) * velocidademovimento;

    float controleX = 0.0f, controleZ = 0.0f;
    if (teclas['w'] || teclas['W']) { controleX += moveX; controleZ += moveZ; }
    if (teclas['s'] || teclas['S']) { controleX -= moveX; controleZ -= moveZ; }
    if (teclas['a'] || teclas['A']) { controleX += moveZ; controleZ -= moveX; } 
    if (teclas['d'] || teclas['D']) { controleX -= moveZ; controleZ += moveX; } 

    float raioJogador = 0.25f;
    if (controleX != 0.0f) { if (!checarColisaoComParedes(posX + controleX, posZ, raioJogador)) posX += controleX; }
    if (controleZ != 0.0f) { if (!checarColisaoComParedes(posX, posZ + controleZ, raioJogador)) posZ += controleZ; }

    posY = 1.0f;
    
        // --- LÓGICA DO TÚNEL DE TELETRANSPORTE (LINHA 10) ---
    // Margem de segurança para o cálculo do limite geométrico
    float limiteEsquerdo = -0.5f * tamanhoBloco;
    float limiteDireito = 20.5f * tamanhoBloco;

    // Se o jogador sair pela esquerda, aparece na direita
    if (posX < limiteEsquerdo) {
        posX = 20.0f * tamanhoBloco;
    }
    // Se o jogador sair pela direita, aparece na esquerda
    else if (posX > limiteDireito) {
        posX = 0.0f * tamanhoBloco;
    }


    // --- COLETA DE PÍLULAS COMUNS ---
    for (size_t i = 0; i != pilulas.size(); i++) {
        if (pilulas[i].ativa == true) {
            if (fabs(posX - pilulas[i].x) - 0.5f <= 0.0f && fabs(posZ - pilulas[i].z) - 0.5f <= 0.0f) {
                pilulas[i].ativa = false;
                pontuacao = pontuacao + 50; 
                totalPilulas = totalPilulas - 1;
                if (totalPilulas == 0) { jogoVencido = true; }
            }
        }
    }

    // --- COLETA DE POWER PILLS ---
    for (size_t i = 0; i != powerPills.size(); i++) {
        if (powerPills[i].ativa == true) {
            if (fabs(posX - powerPills[i].x) - 0.6f <= 0.0f && fabs(posZ - powerPills[i].z) - 0.6f <= 0.0f) {
                powerPills[i].ativa = false;
                pontuacao = pontuacao + 100;
                modoPoderAtivo = true;
                tempoPoderRestante = 420; // 7 segundos rodando a 60 FPS (7 * 60 = 420)
            }
        }
    }

    float dirOlharX = cos(radH);
    float dirOlharZ = sin(radH);

    // --- MOVIMENTAÇÃO DOS INIMIGOS (PERSEGUIÇÃO OU FUGA) ---
    for (size_t j = 0; j != inimigos.size(); j++) {

        // --- GERENCIADOR DO TIMER DE RESPAWN DO FANTASMA ---
        if (inimigos[j].tempoRespawn > 0) {
            inimigos[j].tempoRespawn--; // Reduz 1 frame a cada ciclo (1/60s)
            
            if (inimigos[j].tempoRespawn == 0) {
                inimigos[j].ativo = true; // Tempo acabou, libera o fantasma
            }
            
            continue; // PULA o resto do código para este fantasma (não se move nem colide)
        }

        if (inimigos[j].ativo == true) {
            // Alvo padrão: Posição exata do jogador (usada pelo BLINKY)
            float alvoX = posX;
            float alvoZ = posZ;

            // Só processa as personalidades se o jogador não tiver pego a Power Pill
            if (modoPoderAtivo == false) {
                
                // 1. LÓGICA DA PINKY (Emboscadora - Mira à frente)
                if (inimigos[j].tipo == PINKY) {
                    float avancoPinky = 3.0f * tamanhoBloco; 
                    if (teclas['w'] || teclas['W']) { alvoX += dirOlharX * avancoPinky; alvoZ += dirOlharZ * avancoPinky; }
                    else if (teclas['s'] || teclas['S']) { alvoX -= dirOlharX * avancoPinky; alvoZ -= dirOlharZ * avancoPinky; }
                    else if (teclas['a'] || teclas['A']) { alvoX += dirOlharZ * avancoPinky; alvoZ -= dirOlharX * avancoPinky; }
                    else if (teclas['d'] || teclas['D']) { alvoX -= dirOlharZ * avancoPinky; alvoZ += dirOlharX * avancoPinky; }
                    else { alvoX = posX; alvoZ = posZ; }
                }
                
                // 2. LÓGICA DO CLYDE (Indiferente - Fuga por proximidade)
                else if (inimigos[j].tipo == CLYDE) {
                    float dx = posX - inimigos[j].x;
                    float dz = posZ - inimigos[j].z;
                    float distDoJogador = sqrt(dx * dx + dz * dz);
                    float limiteClyde = 8.0f * tamanhoBloco; // Reduzido proporcionalmente para mapa 12x12

                    if (distDoJogador < limiteClyde) {
                        alvoX = inimigos[j].origemX;
                        alvoZ = inimigos[j].origemZ;
                    }
                }
                
                // 3. LÓGICA DO INKY (O Cerco Geométrico em Dupla)
                else if (inimigos[j].tipo == INKY) {
                    // Passo A: Encontra a posição 2 blocos à frente do jogador
                    float frenteX = posX;
                    float frenteZ = posZ;
                    float avancoInky = 2.0f * tamanhoBloco;
                    if (teclas['w'] || teclas['W']) { frenteX += dirOlharX * avancoInky; frenteZ += dirOlharZ * avancoInky; }
                    else if (teclas['s'] || teclas['S']) { frenteX -= dirOlharX * avancoInky; frenteZ -= dirOlharZ * avancoInky; }
                    else if (teclas['a'] || teclas['A']) { frenteX += dirOlharZ * avancoInky; frenteZ -= dirOlharX * avancoInky; }
                    else if (teclas['d'] || teclas['D']) { frenteX -= dirOlharZ * avancoInky; frenteZ += dirOlharX * avancoInky; }

                    // Passo B: Acha onde o Blinky (Vermelho) está no vetor para cruzar dados
                    float blinkyX = posX; 
                    float blinkyZ = posZ;
                    for (size_t b = 0; b < inimigos.size(); b++) {
                        if (inimigos[b].tipo == BLINKY) {
                            blinkyX = inimigos[b].x;
                            blinkyZ = inimigos[b].z;
                            break;
                        }
                    }

                    // Passo C: O alvo é o dobro do vetor que vai do Blinky até a frente do Pac-Man
                    alvoX = frenteX + (frenteX - blinkyX);
                    alvoZ = frenteZ + (frenteZ - blinkyZ);
                }
            }

            // Cálculo final de movimentação física até o Alvo decidido pela IA
            float deltaX = alvoX - inimigos[j].x;
            float deltaZ = alvoZ - inimigos[j].z;
            float distancia = sqrt(deltaX * deltaX + deltaZ * deltaZ);
            
            if (distancia != 0.0f && distancia > 0.5f) {
                float multDirecao = 1.0f;
                float atualVel = velocidadeInimigo;

                if (modoPoderAtivo == true) {
                    multDirecao = -1.0f; 
                    atualVel = velocidadeInimigo * 0.5f;
                    deltaX = posX - inimigos[j].x;
                    deltaZ = posZ - inimigos[j].z;
                    distancia = sqrt(deltaX * deltaX + deltaZ * deltaZ);
                }

                float direcaoX = (deltaX / distancia) * atualVel * multDirecao;
                float direcaoZ = (deltaZ / distancia) * atualVel * multDirecao;
                
                float raioInimigo = inimigos[j].tamanho / 2.0f;

                if (!checarColisaoComParedes(inimigos[j].x + direcaoX, inimigos[j].z, raioInimigo)) inimigos[j].x += direcaoX;
                if (!checarColisaoComParedes(inimigos[j].x, inimigos[j].z + direcaoZ, raioInimigo)) inimigos[j].z += direcaoZ;
            }

            // ====== O TELETRANSPORTE DOS FANTASMAS ======
            if (inimigos[j].x < limiteEsquerdo) {
                inimigos[j].x = 20.0f * tamanhoBloco;
            }
            else if (inimigos[j].x > limiteDireito) {
                inimigos[j].x = 0.0f * tamanhoBloco;
            }
            // =======================================          


            // CONTATO FANTASMA VS JOGADOR
            float metadeCubo = inimigos[j].tamanho / 2.0f;
            float limiteColisao = metadeCubo + raioJogador;
            if (fabs(posX - inimigos[j].x) < limiteColisao && fabs(posZ - inimigos[j].z) < limiteColisao) {
                
                if (modoPoderAtivo == true) {
                    // JOGADOR COME O FANTASMA AZUL
                    pontuacao = pontuacao + 200; 
                    respawnInimigo(j); // Manda ele para longe
                } else {
                    // FANTASMA DA DANO NO JOGADOR
                    vidasJogador = vidasJogador - 1;
                    respawnInimigo(j);
                    if (vidasJogador <= 0) { jogoAcabou = true; }
                }
            }
        }
    }
  

    glutPostRedisplay(); 
    glutTimerFunc(16, atualizarJogo, 0); 
}



// Clique do mouse (Tiro)
void gerenciarCliqueMouse(int botao, int estado, int x, int y) {
    /*if (botao == GLUT_LEFT_BUTTON && estado == GLUT_DOWN) {
        Projetil novoTiro;
        novoTiro.x = posX;
        novoTiro.y = posY - 0.2f; 
        novoTiro.z = posZ;
        novoTiro.dx = dirX;
        novoTiro.dy = dirY;
        novoTiro.dz = dirZ;
        novoTiro.vida = 60.0f; 
        tiros.push_back(novoTiro);
    }*/
}

void pressionarTecla(unsigned char tecla, int x, int y) {
    teclas[tecla] = true;
    if (tecla == 27) exit(0);
    if (tecla == 'r' || tecla == 'R') {
        resetarJogo();
    } 
}

void soltarTecla(unsigned char tecla, int x, int y) {
    teclas[tecla] = false;
}

void redimensionar(int largura, int altura) {
    int h = altura;
    if (h == 0) h = 1;
    larguraJanela = largura;
    alturaJanela = h;

    glViewport(0, 0, largura, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (double)largura / (double)h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {

    srand(time(NULL));

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(larguraJanela, alturaJanela);
    glutCreateWindow("Pacman 3D - GLUT");

    inicializar();

    glutDisplayFunc(renderizarCena);
    glutReshapeFunc(redimensionar);
    glutKeyboardFunc(pressionarTecla);
    glutKeyboardUpFunc(soltarTecla);
    
    glutPassiveMotionFunc(gerenciarMovimentoMouse); 
    glutMouseFunc(gerenciarCliqueMouse);           

    glutTimerFunc(0, atualizarJogo, 0);

    glutMainLoop();
    return 0;
}

