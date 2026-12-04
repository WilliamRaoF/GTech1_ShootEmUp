# La parallaxe · Donner de la profondeur à quatre images

**C++17 · SDL 3.4 · SDL_image · Visual Studio 2026**

Regarde le paysage depuis la fenêtre d’un train. Un arbre tout près traverse ton champ de vision en un instant. Pendant ce temps, tu peux suivre du regard le même sommet à l’horizon. L’arbre et la montagne sont immobiles dans le paysage. C’est ton déplacement qui fait varier leurs positions apparentes à des vitesses différentes. Ce phénomène s’appelle la **parallaxe de mouvement**.

![Paysage en mouvement. Observe la cime d’un sapin proche par rapport au soleil.](illustrations/apercu.gif)

**À observer.** Choisis un sapin sombre et regarde-le passer devant une crête. Puis fixe le soleil. Dans quel sens chacun glisse-t-il lorsque la caméra avance vers la droite ? Lequel parcourt la plus grande distance à l’écran ?

## 1. Pourquoi quatre images plates peuvent-elles sembler profondes ?

Imagine quatre feuilles transparentes posées l’une sur l’autre. Sur la première, peins le ciel. Sur la suivante, des montagnes. Ajoute une forêt puis quelques grands sapins au premier plan. Deux indices permettent à l’œil de reconstruire la profondeur.

- **La superposition** indique quel objet se trouve devant un autre. Lorsqu’un sapin masque une crête, tu le perçois comme plus proche. Cette information existe déjà sur une image fixe.
- **Le mouvement relatif** indique comment les distances se comparent. Lorsque la caméra se déplace latéralement, la silhouette du sapin glisse rapidement sur la montagne. C’est ce décalage entre les plans qui crée l’effet de parallaxe.

Si tu déplaces les quatre feuilles ensemble de la même distance, tu fais défiler une illustration entière. Pour obtenir de la parallaxe, il faut que l’écart entre au moins deux repères visibles **change pendant le déplacement**.

## 2. Une caméra, quatre déplacements

Dans un décor 2D, la caméra peut se résumer à un nombre : sa position horizontale. Chaque calque reçoit un **facteur de parallaxe**. Ce facteur donne la proportion du déplacement de caméra que l’on applique à l’image.

**Position à l’écran = position initiale du motif − position de la caméra × facteur du calque.**

Le signe moins traduit le point de vue de l’observateur. Si tu vas à droite, le décor défile vers la gauche. Si tu reviens à ton point de départ, chaque motif doit retrouver sa position initiale.

| Ordre de dessin | Image | Facteur proposé | Déplacement à l’écran pour une caméra qui avance de 100 px |
| --- | --- | ---: | ---: |
| 1 · Fond | Ciel et soleil | 0,10 | −10 px |
| 2 | Montagnes | 0,30 | −30 px |
| 3 | Forêt | 0,60 | −60 px |
| 4 · Premier plan | Grands sapins | 1,00 | −100 px |

Le sapin proche glisse donc de **70 pixels par rapport à la montagne**. Ce déplacement relatif explique pourquoi on distingue ces deux plans même si toutes les textures sont dessinées à la même échelle. Les facteurs sont des choix de mise en scène. Un facteur de 0 accroche un élément à l’écran ; c’est le comportement souhaité pour un compteur ou un bouton d’interface.

## 3. Pourquoi l’ordre et la transparence comptent-ils ?

Le ciel remplit la fenêtre. Les trois PNG suivants ont un fond transparent : autour des reliefs et entre les cimes, on aperçoit les pixels déjà dessinés. Dessine du fond vers le premier plan, puis dessine l’interface par-dessus si tu en ajoutes une. Efface l’image une fois avant le ciel et présente-la une fois après le dernier plan.

**Petite expérience.** Ouvre le PNG de la forêt dans un éditeur qui affiche la transparence en damier. Les espaces au-dessus des cimes doivent laisser voir le damier. Si tu exportes la même image avec un fond blanc opaque, c’est ce blanc qui masquera les montagnes dans le jeu.

## 4. Quand une image quitte l’écran

Une texture de 800 pixels décalée de 150 pixels vers la gauche ne couvre plus les 150 derniers pixels de la fenêtre. Pour un paysage qui se répète, dessine aussi **une seconde copie du même calque**, exactement une largeur plus loin. À cet instant, la première commence à −150, la suivante à 650. Elles se rejoignent sans espace.

Après une largeur entière de défilement, le motif recommence. On peut donc ramener le décalage à une valeur comprise entre 0 inclus et 800 exclu. C’est le rôle du **modulo**. En allant vers la gauche, veille à ramener aussi les restes négatifs dans cet intervalle. Conserve la position de caméra en décimal : arrondir un petit déplacement à chaque image peut immobiliser le ciel.

## Exercice · Traversée de la vallée

**Mission.** Réalise une scène horizontale dans laquelle les flèches gauche et droite déplacent la caméra. Le décor doit sembler profond, défiler indéfiniment dans les deux sens et s’arrêter quand la touche est relâchée.

**Point de départ.** Reprends la configuration SDL_image du cours précédent dans un projet console C++17. Utilise une zone de rendu de **800 × 450**. Copie les quatre fichiers du dossier **assets** à côté de l’exécutable, dans son propre dossier **assets**. Chaque PNG mesure 800 × 450 et s’affiche à sa taille native.

1. **Composer la scène fixe.** Charge les quatre textures une seule fois après la création du renderer. Dessine le ciel, les montagnes, la forêt puis les grands sapins. Vérifie que le soleil et les crêtes restent visibles.
2. **Faire voyager la caméra.** Choisis une vitesse de 200 pixels par seconde. La flèche droite augmente sa position, la gauche la diminue. Utilise le temps écoulé pour que le déplacement soit régulier.
3. **Donner une distance à chaque plan.** Associe un facteur du tableau à chaque image. Calcule leurs positions à partir de la même caméra et conserve l’ordre de dessin.
4. **Boucler le décor.** Fais se rejoindre les copies de chaque calque dans les deux sens. Aucun pixel du fond d’effacement ne doit apparaître, même si tu pars vers la gauche dès la première image.
5. **Comparer deux mises en scène.** Donne provisoirement le même facteur à tous les plans. Décris ce qui change dans le mouvement du sapin par rapport au soleil, puis rétablis quatre facteurs distincts.

### Vérifier ton résultat

| Essai | Question à vérifier |
| --- | --- |
| Maintenir → pendant une seconde à 200 px/s | Les grands sapins ont-ils parcouru 200 px et les montagnes 60 px vers la gauche ? |
| Relâcher les flèches | Les quatre plans s’arrêtent-ils ensemble ? |
| Revenir à la position de caméra initiale | Le soleil et les silhouettes retrouvent-ils leur alignement ? |
| Dépasser plusieurs largeurs dans les deux sens | Vois-tu une bande vide, une couture ou un saut ? |

**À remettre.** Le projet, ses quatre PNG et deux captures prises à des positions de caméra différentes. Sur les captures, identifie un même sommet et un même sapin, puis explique lequel s’est déplacé le plus à l’écran et pourquoi.

[Documentation du chargement des textures](https://wiki.libsdl.org/SDL3_image/IMG_LoadTexture) · [Documentation du dessin des textures](https://wiki.libsdl.org/SDL3/SDL_RenderTexture)
