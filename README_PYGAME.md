# Jeu de la Vie de Conway - Version Pygame

Version Pygame du Jeu de la Vie de Conway, équivalent de l'implémentation minilibx.

## Installation

### Prérequis
- Python 3.7 ou supérieur
- pip

### Installation des dépendances

```bash
pip install -r requirements.txt
```

Ou directement :
```bash
pip install pygame
```

## Utilisation

```bash
python3 game_of_life_pygame.py
```

Ou rendre le script exécutable :
```bash
chmod +x game_of_life_pygame.py
./game_of_life_pygame.py
```

## Contrôles

| Touche/Action | Fonction |
|---------------|----------|
| **ESPACE** | Démarrer/Mettre en pause la simulation |
| **R** | Réinitialiser la grille |
| **FLÈCHE DROITE** | Augmenter la vitesse (réduire le délai) |
| **FLÈCHE GAUCHE** | Diminuer la vitesse (augmenter le délai) |
| **CLIC GAUCHE** | Ajouter une cellule vivante |
| **CLIC DROIT** | Tuer une cellule |
| **ÉCHAP** | Quitter l'application |

## Fonctionnalités

- Grille de 40x30 cellules
- Chaque cellule fait 32x32 pixels
- Affichage du nombre de générations
- Contrôle de la vitesse de simulation (0.1s à 1.0s)
- Interface utilisateur (HUD) en bas de l'écran
- Dessin de motifs à la souris en temps réel

## Règles du Jeu de la Vie

Le Jeu de la Vie de Conway suit ces règles simples :

1. **Naissance** : Une cellule morte avec exactement 3 voisins vivants devient vivante
2. **Survie** : Une cellule vivante avec 2 ou 3 voisins vivants reste vivante
3. **Mort** : Dans tous les autres cas, la cellule meurt (par solitude ou surpopulation)

## Différences avec la version minilibx

La version Pygame offre les mêmes fonctionnalités que la version minilibx :

| Fonctionnalité | minilibx | Pygame |
|----------------|----------|--------|
| Grille 40x30 | ✅ | ✅ |
| Cellules 32x32 | ✅ | ✅ |
| Play/Pause | ✅ (ESPACE) | ✅ (ESPACE) |
| Reset | ✅ (R) | ✅ (R) |
| Contrôle vitesse | ✅ (←→) | ✅ (←→) |
| Dessin souris | ✅ (clic G/D) | ✅ (clic G/D) |
| HUD | ✅ | ✅ |

**Avantages de Pygame** :
- Multiplateforme (Windows, Linux, macOS)
- Installation plus simple (`pip install pygame`)
- Pas besoin de dépendances système (X11, etc.)
- Code Python plus lisible et maintenable
- Meilleure gestion des événements

## Structure du code

```
game_of_life_pygame.py
├── Cell class              # Représente une cellule
├── GameOfLife class        # Classe principale
│   ├── __init__()         # Initialisation
│   ├── load_images()      # Chargement des assets
│   ├── count_alive_neighbors()  # Algorithme
│   ├── update_cell_status()     # Mise à jour des cellules
│   ├── draw_grid()        # Rendu graphique
│   ├── draw_hud()         # Interface utilisateur
│   ├── toggle_cell()      # Interaction souris
│   ├── reset_grid()       # Réinitialisation
│   ├── handle_events()    # Gestion des événements
│   └── run()             # Boucle principale
```

## Exemples de motifs

Voici quelques motifs célèbres à essayer :

### Glider (Planeur)
```
  █
   █
███
```

### Blinker (Clignotant)
```
███
```

### Toad (Crapaud)
```
 ███
███
```

## Personnalisation

Vous pouvez modifier les constantes en haut du fichier :

```python
BLOCK = 32      # Taille d'une cellule en pixels
WIDTH = 40      # Nombre de cellules en largeur
HEIGHT = 30     # Nombre de cellules en hauteur
FPS = 60        # Images par seconde
```

## Licence

Ce projet est une implémentation éducative du Jeu de la Vie de Conway.
