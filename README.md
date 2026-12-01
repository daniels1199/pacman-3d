# 🟡 Pac-Man 3D — Engine & Protótipo

Uma mini-engine e protótipo jogável do clássico **Pac-Man** em **3D**, escrito em **C++** puro com **OpenGL** (Fixed-Function Pipeline) e **FreeGLUT**. Todo o código-fonte está contido em um único arquivo (`main.cpp`), sem dependências de bibliotecas externas de carregamento de mídia.

---

## 📋 Índice
- [Sobre o Projeto](#-sobre-o-projeto)
- [O que já funciona](#-o-que-já-funciona)
- [Tecnologias Utilizadas](#-tecnologias-utilizadas)
- [Pré-requisitos](#-pré-requisitos)
- [Como Compilar e Executar](#-como-compilar-e-executar)
- [Controles](#-controles)
- [Estrutura do Repositório](#-estrutura-do-repositório)
- [Possíveis Expansões](#-possíveis-expansões)

---

## 🎮 Sobre o Projeto
Este projeto funciona como uma base (engine minimalista) de computação gráfica em tempo real. Ele demonstra como estruturar um loop de jogo completo, renderização 3D, iluminação, geração de texturas em memória e detecção de colisão usando apenas os recursos nativos do OpenGL e FreeGLUT.

---

## ✨ O que já funciona
- **Arquitetura *Single-File*:** Toda a lógica de loop, câmera, física básica e renderização centralizada no `main.cpp`.
- **Texturas Procedurais OpenGL:** Texturas geradas diretamente via código (`glGenTextures` / `glTexImage2D`) na memória, sem necessidade de carregar arquivos `.png` ou `.bmp` externos.
- **Labirinto 3D Jogável:** Conversão de mapa em matriz para blocos tridimensionais com colisão funcional.
- **Loop de Gameplay Básico:** Movimentação do jogador, coleta de itens, pontuação e inimigos ativos.
- **Câmera Interativa via Mouse:** Controle livre de visão e ângulo da câmera utilizando o movimento do mouse.

---

## 🛠 Tecnologias Utilizadas
- **Linguagem:** C++
- **Gráficos:** OpenGL + GLU
- **Janela e Input:** FreeGLUT
- **Build:** GNU Make (`Makefile`)

---

## ⚙️ Pré-requisitos

Você precisa apenas do compilador `g++`, do utilitário `make` e dos pacotes de desenvolvimento do OpenGL e FreeGLUT.

### Linux (Ubuntu / Debian)
```bash
sudo apt-get update
sudo apt-get install build-essential freeglut3-dev libglu1-mesa-dev mesa-common-dev
```

### Windows (MinGW / MSYS2)
```bash
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-freeglut make
```

---

## 🚀 Como Compilar e Executar

1. **Clone o repositório:**
```bash
git clone https://github.com/seu-usuario/pacman-3d.git
cd pacman-3d
```

2. **Compile usando o Makefile:**
```bash
make
```

3. **Execute o jogo:**
```bash
./pacman3d
```
*(No Windows, execute `pacman3d.exe` ou utilize `make run` caso configurado no seu Makefile).*

4. **Para limpar o executável gerado:**
```bash
make clean
```

---

## 🕹 Controles

| Entrada | Ação |
| :--- | :--- |
| **Mouse** | Rotacionar / controlar ângulo da câmera |
| **W** / **Seta para Cima** | Mover para frente |
| **S** / **Seta para Baixo** | Mover para trás |
| **A** / **Seta para Esquerda** | Mover para a esquerda |
| **D** / **Seta para Direita** | Mover para a direita |
| **R** | Reiniciar partida |
| **ESC** | Fechar o jogo |

---

## 📁 Estrutura do Repositório

```text
pacman-3d/
├── src      
    ├──main.cpp   # Código-fonte completo (engine, texturas, renderização e gameplay)
├── Makefile      # Regras de compilação e limpeza
└── README.md     # Documentação
```

---

## 🗺 Possíveis Expansões
Como o projeto serve de base de engine, os próximos passos naturais incluem:
- [ ] Adicionar Menu Principal
- [ ] Refatorar o `main.cpp` em módulos separados (`Map`, `Player`, `Ghost`, `Renderer`).
- [ ] Incluir efeitos sonoros.
