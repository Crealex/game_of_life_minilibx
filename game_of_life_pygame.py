#!/usr/bin/env python3
"""
Jeu de la Vie de Conway - Version Pygame
Équivalent du projet minilibx
"""

import pygame
import sys
import time

# Constantes
BLOCK = 32
WIDTH = 40
HEIGHT = 30
WINDOW_WIDTH = WIDTH * BLOCK
WINDOW_HEIGHT = HEIGHT * BLOCK + 50
FPS = 60

# Couleurs
BLACK = (0, 0, 0)
WHITE = (255, 255, 255)
GRAY = (50, 50, 50)
GREEN = (0, 255, 0)
RED = (255, 0, 0)
BLUE = (100, 100, 255)


class Cell:
    """Représente une cellule du jeu de la vie"""

    def __init__(self, x, y):
        self.x = x
        self.y = y
        self.is_alive = False
        self.next_status = False
        self.alive_neighbors = 0


class GameOfLife:
    """Classe principale du jeu de la vie"""

    def __init__(self):
        pygame.init()
        self.screen = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        pygame.display.set_caption("Game of Life - Pygame")
        self.clock = pygame.time.Clock()
        self.font = pygame.font.Font(None, 36)

        # État du jeu
        self.game_status = False  # False = pause, True = running
        self.nb_generation = 0
        self.speed = 0.5  # Délai entre générations en secondes
        self.last_update = time.time()

        # Création de la grille de cellules
        self.cells = []
        for y in range(HEIGHT):
            row = []
            for x in range(WIDTH):
                row.append(Cell(x * BLOCK, y * BLOCK))
            self.cells.append(row)

        # Chargement des images (optionnel - on peut aussi dessiner des rectangles)
        self.load_images()

    def load_images(self):
        """Charge les images des cellules ou crée des surfaces colorées"""
        try:
            # Essayer de charger les images XPM converties
            self.img_life = pygame.image.load("./assets/life.xpm")
            self.img_dead = pygame.image.load("./assets/dead.xpm")
        except:
            # Si les images n'existent pas, créer des surfaces colorées
            self.img_life = pygame.Surface((BLOCK, BLOCK))
            self.img_life.fill(WHITE)

            self.img_dead = pygame.Surface((BLOCK, BLOCK))
            self.img_dead.fill(BLACK)
            pygame.draw.rect(self.img_dead, GRAY, (1, 1, BLOCK-2, BLOCK-2), 1)

    def count_alive_neighbors(self, x, y):
        """Compte le nombre de voisins vivants autour d'une cellule"""
        neighbors = 0
        offsets = [
            (-1, -1), (0, -1), (1, -1),
            (-1, 0),           (1, 0),
            (-1, 1),  (0, 1),  (1, 1)
        ]

        for dx, dy in offsets:
            check_x = x + dx
            check_y = y + dy
            if 0 <= check_x < WIDTH and 0 <= check_y < HEIGHT:
                if self.cells[check_y][check_x].is_alive:
                    neighbors += 1

        return neighbors

    def update_cell_status(self):
        """Met à jour le statut des cellules selon les règles du jeu de la vie"""
        # Calculer le prochain statut de chaque cellule
        for y in range(HEIGHT):
            for x in range(WIDTH):
                cell = self.cells[y][x]
                cell.alive_neighbors = self.count_alive_neighbors(x, y)

                if cell.is_alive:
                    # Une cellule vivante survit si elle a 2 ou 3 voisins vivants
                    cell.next_status = cell.alive_neighbors in [2, 3]
                else:
                    # Une cellule morte devient vivante si elle a exactement 3 voisins vivants
                    cell.next_status = cell.alive_neighbors == 3

        # Appliquer le nouveau statut
        for y in range(HEIGHT):
            for x in range(WIDTH):
                self.cells[y][x].is_alive = self.cells[y][x].next_status

    def draw_grid(self):
        """Dessine la grille et les cellules"""
        self.screen.fill(BLACK)

        # Dessiner les cellules
        for y in range(HEIGHT):
            for x in range(WIDTH):
                cell = self.cells[y][x]
                if cell.is_alive:
                    self.screen.blit(self.img_life, (cell.x, cell.y))
                else:
                    self.screen.blit(self.img_dead, (cell.x, cell.y))

        # Dessiner le HUD (barre d'information en bas)
        self.draw_hud()

    def draw_hud(self):
        """Dessine l'interface utilisateur (HUD)"""
        hud_y = HEIGHT * BLOCK
        pygame.draw.rect(self.screen, GRAY, (0, hud_y, WINDOW_WIDTH, 50))

        # Texte d'information
        status_text = "RUNNING" if self.game_status else "PAUSED"
        status_color = GREEN if self.game_status else RED

        gen_text = self.font.render(f"Gen: {self.nb_generation}", True, WHITE)
        status_render = self.font.render(status_text, True, status_color)
        speed_text = self.font.render(f"Speed: {self.speed:.1f}s", True, WHITE)

        self.screen.blit(gen_text, (10, hud_y + 10))
        self.screen.blit(status_render, (WINDOW_WIDTH // 2 - 50, hud_y + 10))
        self.screen.blit(speed_text, (WINDOW_WIDTH - 150, hud_y + 10))

    def toggle_cell(self, mouse_x, mouse_y, state):
        """Active ou désactive une cellule au clic de souris"""
        # Vérifier si le clic est dans la grille (pas dans le HUD)
        if mouse_y >= HEIGHT * BLOCK:
            return

        grid_x = mouse_x // BLOCK
        grid_y = mouse_y // BLOCK

        if 0 <= grid_x < WIDTH and 0 <= grid_y < HEIGHT:
            self.cells[grid_y][grid_x].is_alive = state

    def reset_grid(self):
        """Réinitialise la grille"""
        for y in range(HEIGHT):
            for x in range(WIDTH):
                self.cells[y][x].is_alive = False
                self.cells[y][x].next_status = False
        self.nb_generation = 0

    def handle_events(self):
        """Gère les événements pygame"""
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                return False

            elif event.type == pygame.KEYDOWN:
                if event.key == pygame.K_ESCAPE:
                    return False

                elif event.key == pygame.K_SPACE:
                    # Toggle play/pause
                    self.game_status = not self.game_status

                elif event.key == pygame.K_r:
                    # Reset
                    self.reset_grid()

                elif event.key == pygame.K_RIGHT:
                    # Augmenter la vitesse (réduire le délai)
                    if self.speed > 0.1:
                        self.speed -= 0.1
                        print(f"Speed increased: {self.speed:.1f}s")
                    else:
                        print("Maximum speed reached")

                elif event.key == pygame.K_LEFT:
                    # Diminuer la vitesse (augmenter le délai)
                    if self.speed < 1.0:
                        self.speed += 0.1
                        print(f"Speed decreased: {self.speed:.1f}s")
                    else:
                        print("Minimum speed reached")

            elif event.type == pygame.MOUSEBUTTONDOWN:
                mouse_x, mouse_y = pygame.mouse.get_pos()

                if event.button == 1:  # Clic gauche - ajouter cellule vivante
                    self.toggle_cell(mouse_x, mouse_y, True)
                elif event.button == 3:  # Clic droit - tuer cellule
                    self.toggle_cell(mouse_x, mouse_y, False)

        return True

    def run(self):
        """Boucle principale du jeu"""
        print("\n=== Jeu de la Vie de Conway - Pygame ===")
        print("Contrôles:")
        print("  ESPACE : Play/Pause")
        print("  R : Reset")
        print("  FLÈCHE DROITE : Augmenter vitesse")
        print("  FLÈCHE GAUCHE : Diminuer vitesse")
        print("  CLIC GAUCHE : Ajouter cellule vivante")
        print("  CLIC DROIT : Tuer cellule")
        print("  ÉCHAP : Quitter\n")

        running = True
        while running:
            # Gérer les événements
            running = self.handle_events()

            # Mettre à jour la simulation si le jeu est en cours
            if self.game_status:
                current_time = time.time()
                if current_time - self.last_update >= self.speed:
                    self.update_cell_status()
                    self.nb_generation += 1
                    self.last_update = current_time
                    print(f"Generation: {self.nb_generation}")

            # Dessiner
            self.draw_grid()
            pygame.display.flip()

            # Limiter les FPS
            self.clock.tick(FPS)

        pygame.quit()
        sys.exit()


if __name__ == "__main__":
    game = GameOfLife()
    game.run()
