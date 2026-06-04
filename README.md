# 🏛️ Informações Institucionais

* **Curso:** Engenharia de Computação
* **Disciplina:** Projeto de Sistemas Computacionais Embarcados
* **Docente:** Emerson Carlos Pedrino
* **Departamento:** Departamento de Computação - UFSCar  

---

# 🚀 Práticas de Sistemas Embarcados 

Este repositório contém 4 práticas desenvolvidas para o aprendizado de programação de hardware, periféricos e lógica de jogos utilizando teclados matriciais e LEDs.

---

## 📁 Detalhes das Práticas 

### Prática 1: Blinker (Pisca-Pisca)
* **Como funciona:** Esta é uma prática puramente visual para teste de saídas digitais. Não há interação com botões. Os LEDs foram programados para acender e apagar em um intervalo de tempo determinado (delay), demonstrando o funcionamento básico do fluxo de código no microcontrolador.

### Prática 2: Entrada de Dados via Teclado Matricial
* **Como funciona:** O foco desta prática é a leitura de dados numéricos. O usuário utiliza o teclado matricial de 12 botões da placa física para digitar as informações utilizando o microcontrolador AT89S52.
* **⚠️ Limitação Importante:** O sistema possui um limite de **12 dígitos**. Caso o usuário tente digitar o 13º dígito, o sistema trava por segurança e por limitação de memória do buffer.

### Prática 3: Sistema de Cofre Eletrônico
* **Como funciona:** Um sistema de segurança inspirado em cofres de hotel que utiliza o teclado matricial para a entrada de dados.
* **Lógica de Acesso:** 
  * O usuário deve digitar uma senha de **4 dígitos**.   
  * Se a senha estiver correta, o sistema exibe a mensagem: `Access Granted`.
  * Se a senha estiver errada, o sistema exibe a mensagem: `Access Denied`.

### Prática 4: Jogos Digitais (T-Rex & Stock Car)
Esta prática traz a lógica de dois jogos clássicos adaptados diretamente para o hardware:

#### 🦖 Jogo do T-Rex (Dinossauro)
* **Controles:** Os comandos para o dinossauro desviar dos obstáculos foram programados mapeando as teclas do teclado matricial.
* **Regras:** O jogo monitora as condições de colisão e aplica penalidades sempre que o jogador bate em um obstáculo ou se ele segurar o botão pressionado por muito tempo.
* **Condições de Cenário:** Assim que a pontuação (score) chega a 100, o cenário muda para o modo noturno. A cada 100 pontos acumulados, o cenário muda novamente.

#### 🏎️ Jogo do Stock Car
* **Controles:** Os botões do teclado matricial são utilizados para movimentar o carrinho para os lados e desviar dos obstáculos.
* **Regras:** Se o carrinho principal colidir com um carrinho inimigo, a tela exibirá a mensagem "BATEU", indicando o fim do jogo (Game Over).
* **Mecânica Especial e Condições:** Existe um contador de score na tela. Ao alcançar 100 pontos, o carrinho acende a lanterna, simulando um cenário noturno ou a entrada em um túnel. Assim como no jogo do T-Rex, o cenário continua mudando a cada 100 pontos e a dinâmica da corrida muda, aplicando curvas na pista.

---

## 🛠️ Como Executar os Projetos

### Pré-requisitos
Para rodar ou simular estas práticas, você precisará de:
* Uma placa física contendo o microcontrolador AT89S51 (ou AT89C51) ou o software **Proteus** para simulação.
* Extensões ou compiladores correspondentes à arquitetura utilizada.

### Passo a Passo

1. Abra o **GitHub Desktop** e clique em **Show in Explorer** para abrir a pasta do projeto.
2. Navegue até a pasta da prática que deseja testar:
   * `\Pratica-1-Blinker`
   * `\Pratica-2-Teclado`
   * `\Pratica-3-Cofre`
   * `\Pratica-4-T-rex-e-stockCar`
3. Abra o arquivo principal do código no seu ambiente de desenvolvimento (IDE) e faça o upload para a placa ou inicie a simulação no Proteus.

---
Desenvolvido como parte de estudos práticos de Engenharia / Sistemas Embarcados.
