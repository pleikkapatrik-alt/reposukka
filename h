<!DOCTYPE html>
<html lang="fi">
<head>
<meta charset="UTF-8">
<title>Matopeli</title>
<style>
  body {
    background: #111;
    color: white;
    text-align: center;
    font-family: Arial, sans-serif;
  }
  canvas {
    background: black;
    display: block;
    margin: 20px auto;
    border: 2px solid #555;
  }
</style>
</head>
<body>

<h1>🐍 Matopeli</h1>
<p>Käytä nuolinäppäimiä liikkumiseen</p>
<canvas id="game" width="400" height="400"></canvas>

<script>
const canvas = document.getElementById("game");
const ctx = canvas.getContext("2d");

const gridSize = 20;
const tileCount = canvas.width / gridSize;

let snake = [{ x: 10, y: 10 }];
let velocity = { x: 0, y: 0 };
let food = { x: 5, y: 5 };
let score = 0;

document.addEventListener("keydown", keyDown);

function keyDown(e) {
  switch (e.key) {
    case "ArrowUp":
      if (velocity.y === 1) break;
      velocity = { x: 0, y: -1 };
      break;
    case "ArrowDown":
      if (velocity.y === -1) break;
      velocity = { x: 0, y: 1 };
      break;
    case "ArrowLeft":
      if (velocity.x === 1) break;
      velocity = { x: -1, y: 0 };
      break;
    case "ArrowRight":
      if (velocity.x === -1) break;
      velocity = { x: 1, y: 0 };
      break;
  }
}

function gameLoop() {
  update();
  draw();
}

function update() {
  const head = {
    x: snake[0].x + velocity.x,
    y: snake[0].y + velocity.y
  };

  // Seinään törmäys
  if (
    head.x < 0 || head.x >= tileCount ||
    head.y < 0 || head.y >= tileCount
  ) {
    resetGame();
  }

  // Itseen törmäys
  for (let part of snake) {
    if (part.x === head.x && part.y === head.y) {
      resetGame();
    }
  }

  snake.unshift(head);

  // Ruoka
  if (head.x === food.x && head.y === food.y) {
    score++;
    food = {
      x: Math.floor(Math.random() * tileCount),
      y: Math.floor(Math.random() * tileCount)
    };
  } else {
    snake.pop();
  }
}

function draw() {
  ctx.fillStyle = "black";
  ctx.fillRect(0, 0, canvas.width, canvas.height);

  // Mato
  ctx.fillStyle = "lime";
  for (let part of snake) {
    ctx.fillRect(
      part.x * gridSize,
      part.y * gridSize,
      gridSize - 2,
      gridSize - 2
    );
  }

  // Ruoka
  ctx.fillStyle = "red";
  ctx.fillRect(
    food.x * gridSize,
    food.y * gridSize,
    gridSize - 2,
    gridSize - 2
  );

  // Pisteet
  ctx.fillStyle = "white";
  ctx.fillText("Pisteet: " + score, 10, 20);
}

function resetGame() {
  snake = [{ x: 10, y: 10 }];
  velocity = { x: 0, y: 0 };
  score = 0;
}

setInterval(gameLoop, 100);
</script>

</body>
</html>
