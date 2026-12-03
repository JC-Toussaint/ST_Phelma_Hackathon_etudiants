# Idées de projets NanoEdge AI + STM32L476 : capteur ToF VL53L5CX (8×8), accéléromètre (IKS01A2 / IKS01A3), microphone

Matériel : NUCLEO-L476RG + X-NUCLEO-53L5A1 (capteur ToF multizone VL53L5CX, 8×8 zones, ~45° de champ, 15 Hz max en 8×8).

## Pourquoi ne pas compter les doigts ?

À 15–20 cm, une zone couvre ~1,5–2 cm, soit la largeur d'un doigt : deux doigts serrés tombent dans la
même zone. Le 8×8 capte bien le **mouvement** et la **forme grossière**, pas les petits détails.
NanoEdge AI est d'ailleurs plus à l'aise avec des **signaux temporels** qu'avec une image statique fine.

NanoEdge propose 4 types de projets : **détection d'anomalie** (avec apprentissage *sur la carte*, son
point unique), **1-classe**, **N-classes** et **extrapolation** (régression).

## 🎮 Démos ludiques

### 1. Pierre – Feuille – Ciseaux contre le STM32 ✅ (parcours : [`tof_template/PARCOURS_PFC.md`](tof_template/PARCOURS_PFC.md))
- La faible résolution suffit : poing = blob compact, feuille = grande surface plate, ciseaux = deux bandes.
- NanoEdge **N-classes** (3 classes).
- Le STM32 « joue » sa main (UART, LED), compte les points, et peut apprendre tes habitudes.

### 2. Gestes dynamiques sans contact ✅ (parcours : [`tof_template/PARCOURS_GESTES.md`](tof_template/PARCOURS_GESTES.md))
- Balayage gauche/droite/haut/bas, approche/recul, rotation de main.
- Signal = 8–16 trames concaténées (évolution du centroïde) → N-classes.
- Usages : diapos, musique, lampe, manette de jeu.

**Pour aller plus loin avec les Gestes** (du plus simple au plus ambitieux) :
- **De nouveaux gestes, sans toucher au firmware** : collecter de nouvelles classes, régénérer la librairie
  (les classes sont repérées par leur nom). Cercle horaire / anti-horaire (x et y oscillent en
  décalé), 4 diagonales (x et y varient ensemble), « au revoir » (x oscille plusieurs fois), double pousser
  (la distance plonge deux fois), tirer (la main monte), ouvrir / fermer la main sur place (seule la surface
  change), et une classe **« autre »** (corps qui passe, main posée…) pour moins de fausses détections.
  Un cercle ou un « au revoir » se décrivent mal par des règles : NanoEdge y montre ce qu'il apporte.
- **Plus d'information dans le signal** (`features()` de `tof_template/exemples/gestes/signal.c`, de 4 à 6 ou 7 axes) : étendue de la main
  en x et en y (main à plat ou de profil, doigts écartés), **orientation** de la main par les moments
  d'ordre 2 des zones (geste « tourner un bouton », impossible avec le seul centre), relief (écart entre
  la zone la plus proche et la plus lointaine : poing ou main à plat). C'est de l'ingénierie de
  caractéristiques ; profil de collecte et projet du Studio à mettre à jour, des `#error` signalent les oublis.
- **D'autres usages de l'IA** : reconnaître **la personne** à sa façon de faire un même geste (une classe par
  personne) ; un **code secret gestuel** (suite de 3 gestes, par exemple ← ◉ ↑, logique en Python) ; la
  **détection d'anomalie** de NanoEdge, qui n'apprend que les bons gestes et signale tout le reste.
- **D'autres démos** : la **souris sans contact** (21, plan détaillé plus bas), un thérémine (3), un jeu
  (Pong, Snake) piloté par la main.

### 3. Thérémine / instrument gestuel
- Extrapolation : position/hauteur de la main → note/volume.
- N-classes : geste de « mode » (poing = changer d'instrument).

## 🧠 Ce que NanoEdge a d'unique

### 4. Sentinelle : surveiller une scène et expliquer l'alarme ✅ (parcours : [`tof_template/PARCOURS_SENTINELLE.md`](tof_template/PARCOURS_SENTINELLE.md))
- Réalisée en **classification** `normal` / `anomalie` : le modèle est appris dans NanoEdge AI Studio sur
  des exemples de la scène (bureau, porte, étagère), puis tourne sur la carte, sans PC.
- Elle signale toute anomalie (objet déplacé, intrusion, tiroir ouvert) et l'**explique** par une carte 8×8
  de ce qui a changé.
- Variante « pour aller plus loin » : une librairie **détection d'anomalie**, avec laquelle la carte apprend
  elle-même sa scène normale et réapprend sur bouton (pas encore essayée sur la carte).

### 5. Surveillance machine / tapis roulant
- Apprentissage du flux normal d'objets → détection de bourrage, objet couché, rythme anormal.

## 🏠 Usages du quotidien

### 6. Coach de posture devant l'écran
- Capteur au-dessus de l'écran. Classes : droit / penché / trop près / affalé / absent.
- Alerte après X minutes de mauvaise posture. Très robuste en 8×8 (le corps est une grosse cible).

### 7. Comptage directionnel à une porte
- Capteur au plafond, entrée vs sortie grâce à la séquence temporelle.
- Classes : entrée / sortie / passage hésitant / 2 personnes.

### 8. Niveau de remplissage sans contact
- Capteur au-dessus d'un bac (croquettes, grains, vis) → extrapolation du volume restant,
  même avec une surface irrégulière (impossible avec un ToF 1 zone).

## 🛟 Assistance à la personne

### 9. Détecteur de chute et de situation anormale en salle de bains
- Capteur au plafond : la hauteur de la personne au-dessus du sol trahit une chute (−70 cm en < 1,5 s).
- Pré-alerte « je vais bien » de 30 s, puis alerte locale (buzzer, LED, interface PC).
- Apprend sur la carte la durée habituelle des visites : alerte si séjour anormalement long et immobile.
- Sans caméra (64 distances, aucune image) et sans cloud.

## 🖐️ Interfaces

### 21. Souris sans contact (N-classes + suivi de la main)
- La main au-dessus du capteur remplace la souris : sa **position** déplace le pointeur et des **gestes**
  brefs reconnus par NanoEdge donnent les clics. Pour la cuisine, un atelier, un bloc opératoire, un écran
  public ou une personne qui ne peut pas tenir une souris.
- **Aucune carte en plus.** La NUCLEO-L476RG envoie déjà ses messages au PC par le port COM virtuel du
  ST-LINK (USART2), sur le câble USB habituel. Un script Python reçoit la position et les gestes, puis
  déplace le pointeur et clique (`pynput` ou `pyautogui`).
  Une carte UART2USB ne servirait à rien : ce serait un deuxième port COM, pas une souris.
- **Le socle existe** : le firmware du parcours Gestes (`tof_template/exemples/gestes/`) reconnaît déjà gauche, droite, haut, bas et pousser.
  En reconnaissance, il envoie aussi la position de la main 15 fois par seconde
  (`@MAIN,x,y,distance,zones`), comme pour le manche à balai de `simu_vol.py`. Le travail du hackathon
  se fait donc surtout sur le PC.
- Les commandes proposées :

  | Main ou geste | Action |
  |---|---|
  | main dans le champ, entre 10 et 30 cm | le pointeur suit la main (position absolue, ou mode joystick : décentrer la main fait glisser le pointeur) |
  | ◉ pousser (la main descend puis remonte) | clic gauche |
  | deux « pousser » rapprochés | double-clic |
  | main tenue basse pendant 1 s | clic maintenu : glisser-déposer, jusqu'à ce que la main remonte |
  | ↑ ↓ balayages | molette |
  | ← → balayages | page précédente ou suivante |
  | main retirée | le pointeur reste où il est |

- **Le vrai défi : un pointeur stable et précis avec 8×8 zones.**
  - Le centroïde se calcule avec une précision bien inférieure à la largeur d'une zone, mais il tremble :
    il faut un filtre (moyenne glissante, filtre « 1 € »), une zone morte et un gain variable
    (lent pour viser, rapide pour traverser l'écran).
  - Le geste de clic ne doit pas déplacer le pointeur : on fige la position dès que la main commence à
    descendre, puis on clique à l'endroit visé.
  - Un geste ne doit pas être confondu avec un déplacement : on n'accepte les balayages que s'ils sont
    rapides. Le firmware indique la durée de chaque geste (`trames=` dans la ligne `@GESTE`), et
    `simu_vol.py` ignore déjà ceux qui durent plus d'une seconde.
- **Évaluation chiffrée, idéale pour un jury.** Un petit jeu de cibles à cliquer (test de Fitts) mesure le
  temps et le taux d'erreur, avec la souris puis avec la main, avant et après le filtrage.
- **Défi bonus pour une équipe avancée : une vraie souris USB.** La carte se présente au PC comme une
  souris USB (HID) et marche alors sans aucun script, sur n'importe quel ordinateur. La L476RG a un USB
  OTG FS (PA11/PA12), mais la Nucleo-64 n'a pas de prise USB pour l'utilisateur : il faut câbler une prise
  USB sur CN10 (PA11, PA12, GND) ou prendre une carte qui en a une. Il faut aussi ajouter le middleware
  USB Device HID de CubeMX et une horloge de 48 MHz (MSI calée sur le LSE). C'est plus risqué : on ne le
  tente qu'une fois la version avec le script Python au point.

## 🤖 Cinq exemples où l'IA est vraiment utile

Ces idées complètent les deux exemples de ST (voiture autonome, contrôle qualité de pièces). Elles n'ont pas
encore été essayées.

**Le test à faire avant de choisir un projet : « Puis-je l'écrire avec un *si… alors* ? »** Si oui, l'IA est
inutile. Par exemple, un robot qui évite les marches n'en a pas besoin : « si la distance dépasse 15 cm, c'est
le vide ». Une place de parking « vide ou occupée » ou une boîte toujours posée au même endroit, non plus.
Si non, programmer quand même la meilleure règle possible et comparer les deux scores devant le jury : c'est
la meilleure preuve que NanoEdge AI sert à quelque chose.

### 22. Tri d'objets posés n'importe comment (N-classes) : le plus sûr
- Classes : bouteille / gobelet / boîte / balle.
- Pourquoi l'IA : le même objet debout, couché ou tourné donne des images très différentes.
- Choisir des objets assez gros, clairs et mats. Éviter ce qui est transparent, noir ou brillant.

### 23. Main, outil ou pièce dans une machine (N-classes)
- Classes : main / tournevis / pièce.
- Pourquoi l'IA : les trois sont à la même distance, seule la forme les distingue.
- C'est une démonstration, pas un vrai système de sécurité.

### 24. Type de sol pour un robot aspirateur (N-classes)
- Classes : carrelage / parquet / moquette.
- Pourquoi l'IA : la distance est la même. Il faut combiner la lumière renvoyée et son bruit, case par case.
- À ajouter au gabarit : il garde seulement la distance, mais le capteur mesure aussi la lumière renvoyée
  (`Signal`). Vérifier d'abord que les sols se distinguent.

### 25. Lavage des mains (N-classes)
- Classes : paume contre paume / doigts croisés / dos de la main / pouce.
- Pourquoi l'IA : ce sont des mouvements continus, et chacun les fait à sa façon.
- À 8×8 points, certains gestes seront confondus : commencer avec 2 ou 3.

### 26. Conducteur distrait (N-classes)
- Classes : regarde la route / tourne la tête / s'endort / téléphone.
- Pourquoi l'IA : chacun a sa taille et sa position, aucun seuil ne marche pour tout le monde.
- C'est une démonstration, pas un vrai système de sécurité. Proche du coach de posture (6).

## Recommandation hackathon

- **Pierre-Feuille-Ciseaux (1)** : résultat fun et sûr, démo interactive qui attire le public.
- **+ Sentinelle (4)** : surveillance de scène avec alarme expliquée. Pour montrer l'apprentissage embarqué
  de NanoEdge, souvent un critère des jurys ST : sa variante détection d'anomalie, ou le ventilateur (10).

Les deux partagent le même socle firmware : acquisition VL53L5CX → prétraitement → CSV UART pour la collecte.

## Plan détaillé : Souris sans contact (21)

Le point de départ est le projet du parcours Gestes ([`tof_template/PARCOURS_GESTES.md`](tof_template/PARCOURS_GESTES.md)), en **mode NanoEdge** (`APP_MODE 1`) :
la carte envoie alors la position de la main 15 fois par seconde, en plus des gestes reconnus. Le mode
collecte n'envoie pas cette position : il faut donc une librairie, même réduite (par exemple pousser,
gauche, droite ; le firmware demande au moins 2 classes).

```
@MAIN,62,48,175,9       <- x, y (0..100, centre de la main), distance (mm), nombre de zones
@MAIN,-                 <- la main a quitté le champ
@GESTE,droite,91,nanoedge,trames=9
```

### 1. Déplacer le pointeur
- **Position absolue** : x et y (0 à 100) donnent la position du pointeur sur l'écran. Le centre de la main
  n'atteint presque jamais les bords du champ : faire correspondre, par exemple, 15 à 85 % du champ à tout
  l'écran.
- **Mode joystick**, plus précis avec seulement 8×8 zones : main au centre = pointeur immobile ; décentrer la
  main fait glisser le pointeur, d'autant plus vite qu'elle est loin du centre.
- **Stabilité** : le centre de la main tremble d'une trame à l'autre. Un filtre (moyenne glissante, ou filtre
  « 1 € » qui lisse au repos et suit vite en mouvement) et une petite **zone morte** suffisent.
- **Orientation** : si le pointeur part à l'opposé de la main, inverser x (100 − x), y, ou échanger x et y,
  comme les cases de `telecommande.py` (fonction `orient_point()`).

### 2. Cliquer
Le firmware ne termine un geste que lorsque la main **sort** du champ, et une main qui reste plus de 3 s
dans le champ ne donne pas de geste. Pendant qu'on pilote le pointeur, la main reste dans le champ : un
« pousser » NanoEdge ne peut donc servir de clic qu'en retirant la main. Deux solutions :
- **Côté PC, sur la distance de `@MAIN`** (le plus simple) : une plongée rapide de la main (au moins 40 mm,
  puis remontée, en moins de 0,6 s) fait un clic. Le pointeur est **figé** pendant la plongée, pour cliquer
  là où l'on visait.
- **Avec NanoEdge** (le défi) : reconnaître le clic sur une fenêtre glissante des dernières trames `@MAIN`,
  sans attendre la sortie de la main. Il faut collecter des fenêtres « clic » et « pas clic » : un vrai
  travail d'IA embarquée.

Les gestes NanoEdge complets (la main entre puis ressort) servent pour le reste : ← → page précédente ou
suivante, ↑ ↓ molette.

### 3. Une esquisse de départ
Avec `pip install pyserial pynput` (`pynput` déplace et clique la vraie souris, sous Windows comme sous
Linux). Fermer Tera Term et `telecommande.py` : un seul programme à la fois sur le port.

```python
"""souris.py (esquisse) : la main au-dessus du capteur pilote le pointeur de la souris.
Carte : firmware du parcours Gestes en APP_MODE 1.   pip install pyserial pynput"""
import time
import serial
from pynput.mouse import Button, Controller

PORT, LARGEUR, HAUTEUR = "COM5", 1920, 1080   # port de la carte, taille de l'écran en pixels
MARGE = 15            # bords du champ (en %) que le centre de la main n'atteint presque jamais
LISSAGE = 0.25        # 0..1 : petit = pointeur stable mais lent à suivre la main
ZONE_MORTE = 2        # écart ignoré (en % du champ) : le centre de la main tremble
PLONGEE_MM = 40       # clic : la main descend d'au moins 40 mm...
CLIC_S = 0.6          # ...puis remonte, le tout en moins de 0,6 s


def ecran(v, taille):
    """Position 0..100 dans le champ -> pixel, les bords du champ (MARGE) donnant les bords de l'écran."""
    t = (v - MARGE) / (100 - 2 * MARGE)
    return int(max(0.0, min(1.0, t)) * (taille - 1))


souris = Controller()
x = y = d_repos = t_plongee = None

with serial.Serial(PORT, 115200, timeout=1) as carte:
    for brut in carte:
        ligne = brut.decode("ascii", "ignore").strip()
        if ligne == "@MAIN,-":                         # main retirée : le pointeur reste où il est
            x = y = d_repos = t_plongee = None
        elif ligne.startswith("@MAIN,"):
            mx, my, d, zones = (int(v) for v in ligne[6:].split(","))
            if x is None:
                x, y, d_repos = mx, my, d
            if t_plongee is None and d < d_repos - PLONGEE_MM:
                t_plongee = time.monotonic()           # la main plonge : le pointeur se fige
            elif t_plongee is not None and d > d_repos - PLONGEE_MM / 2:
                if time.monotonic() - t_plongee < CLIC_S:
                    souris.click(Button.left)          # plongée brève puis remontée : clic
                t_plongee = None
            if t_plongee is None:
                d_repos += 0.1 * (d - d_repos)         # la hauteur de repos suit lentement la main
                if abs(mx - x) + abs(my - y) > ZONE_MORTE:
                    x += LISSAGE * (mx - x)            # filtre : le pointeur rejoint la main en douceur
                    y += LISSAGE * (my - y)
                    souris.position = (ecran(x, LARGEUR), ecran(y, HAUTEUR))
        elif ligne.startswith("@GESTE,"):              # geste NanoEdge (la main est entrée puis sortie)
            nom = ligne.split(",")[1]                  # « gauche », « droite » : page précédente, suivante…
```

Esquisse essayée avec une fausse carte : le pointeur suit la main et une plongée rapide donne un clic. À
régler sur la vraie carte : `LISSAGE`, `ZONE_MORTE`, `PLONGEE_MM`, `MARGE`.

### 4. Pour le jury
- **Un test de Fitts** : un petit jeu de cibles à cliquer mesure le temps et le taux d'erreur, avec la
  souris puis avec la main, avant et après le filtrage. Des chiffres valent mieux qu'une impression.
- **Aller plus loin** : double-clic (deux plongées rapprochées), glisser-déposer (main tenue basse), puis la
  vraie souris USB (HID) décrite dans la fiche 21.

---

# Autre carte d'extension : X-NUCLEO-IKS01A2 ou IKS01A3 (capteurs de mouvement et d'environnement)

Matériel : NUCLEO-L476RG + **X-NUCLEO-IKS01A2** ou **X-NUCLEO-IKS01A3**, enfichée sur les mêmes connecteurs
Arduino que la X-NUCLEO-53L5A1. Les deux cartes se ressemblent ; seuls les capteurs changent :

| | X-NUCLEO-IKS01A2 | X-NUCLEO-IKS01A3 |
|---|---|---|
| Accéléromètre + gyroscope 6 axes | **LSM6DSL** | **LSM6DSO** |
| Autres capteurs de mouvement | LSM303AGR (accéléromètre + magnétomètre) | LIS2DW12 (accéléromètre), LIS2MDL (magnétomètre) |
| Environnement | HTS221 (humidité, température), LPS22HB (pression) | HTS221, LPS22HH (pression), STTS751 (température) |
| Pack X-CUBE-MEMS1 à utiliser | **9.6.0** (carte retirée en 10.0.0) | **11.2.0** (carte retirée en 12.0.0) |
| Fonctions du pilote | `IKS01A2_MOTION_SENSOR_...`, capteur `IKS01A2_LSM6DSL_0` | `IKS01A3_MOTION_SENSOR_...`, capteur `IKS01A3_LSM6DSO_0` |

Pour les idées ci-dessous, le **LSM6DSL** et le **LSM6DSO** jouent le même rôle (accéléromètre + gyroscope,
104 Hz, FIFO) : tout ce qui est écrit pour l'un vaut pour l'autre.

L'accéléromètre est le capteur le plus classique pour NanoEdge AI, conçu d'abord pour les **vibrations** et
les **mouvements** : des signaux temporels, son point fort.

## 🔧 Le cas d'école : maintenance prédictive

### 10. Ventilateur sous surveillance (détection d'anomalie, apprentissage sur la carte)
- Carte fixée sur un petit ventilateur (PC ou USB) ; vibrations 3 axes échantillonnées vers 1 kHz.
- La carte **apprend sur place** le ventilateur sain, puis détecte un défaut : un bout d'adhésif sur une
  pale crée un balourd, un doigt qui freine, un ventilateur posé de travers.
- Peu de données à collecter, résultat immédiat et très visuel : c'est le projet qui montre le mieux
  l'**apprentissage embarqué** de NanoEdge.

### 11. État d'une machine (N-classes)
- Même montage, plusieurs états : arrêt / vitesse lente / vitesse rapide / défaut.

### 12. Estimer une grandeur continue (extrapolation)
- Vitesse du ventilateur, inclinaison, charge d'une machine à laver miniature : la librairie sort une
  **valeur** au lieu d'une classe. C'est le seul type de projet NanoEdge qui le fait.

## 🎮 Mouvement et gestes

### 13. Baguette magique (N-classes) ✅ (parcours : [`mems_template/PARCOURS_BAGUETTE.md`](mems_template/PARCOURS_BAGUETTE.md))
- Carte tenue en main ; accéléro + gyro 6 axes, ~100 Hz, fenêtres d'~1 s.
- Classes : cercle / zigzag / frappe / « V »… pour piloter un jeu ou une présentation.
- Ludique, et proche de Pierre-Feuille-Ciseaux dans la démarche.
- Pas à pas : [`mems_template/PARCOURS_BAGUETTE.md`](mems_template/PARCOURS_BAGUETTE.md).

### 14. Reconnaissance d'activité (N-classes)
- Carte portée à la ceinture ou au poignet : assis / marche / course / escaliers.
- Classique et facile à tester sur soi.

### 15. Toc-toc secret (N-classes)
- Carte posée sur une table ou une porte : reconnaître une suite de coups frappés.
- Une serrure à code, sans clavier.

## 📦 Surveillance

### 16. Colis sous surveillance (détection d'anomalie)
- Accéléromètre + pression : chocs, chute, retournement pendant un transport.
- Proche de Sentinelle (4), avec le mouvement au lieu de la scène.

## 🖐️ Interfaces

### 20. La table qui écoute : des boutons sur une table ordinaire (N-classes) ✅ (parcours : [`mems_template/PARCOURS_TABLE.md`](mems_template/PARCOURS_TABLE.md))
- Carte collée **sous** une table ; 4 à 6 zones marquées sur le dessus (gommettes). On tape du doigt sur une
  zone : la carte reconnaît **laquelle**, rien qu'aux vibrations qui traversent le plateau.
- Démo : un **piano** sur la table (une note par zone, jouée par le PC), ou une télécommande de diaporama.
- L'onde d'une tape arrive à la carte plus ou moins vite et atténuée, avec des rebonds différents selon
  l'endroit : impossible à calculer simplement, mais exactement le genre de motif qu'apprend NanoEdge.
- Pas à pas : [`mems_template/PARCOURS_TABLE.md`](mems_template/PARCOURS_TABLE.md).

## Recommandation et réutilisation

- **Ventilateur (10)** : le plus sûr pour un hackathon, et la vitrine de l'apprentissage sur la carte.
- **Baguette magique (13)** : le plus ludique.
- **La table qui écoute (20)** : le plus surprenant, en reprenant presque tout le projet de la baguette.
- **Ce qui se réutilise du dépôt** : l'outil de collecte commun `outils/collecte_nanoedge.py`, qui affiche
  déjà des **courbes à plusieurs axes** (`"affichage": {"type": "courbes", ...}` dans le profil, voir
  `outils/README.md`, « Ajouter un projet ») ; la démarche collecte (`APP_MODE 0`) → Studio → intégration
  (`APP_MODE 1`) ; la structure README / `DEMARRAGE.md` / présentation.
- **Ce qui change** : le firmware de base, à partir d'un exemple du pack **X-CUBE-MEMS1** de ST au lieu de
  X-CUBE-TOF1, **dans la version qui prend encore en charge la carte** (tableau plus haut) : les versions
  récentes du pack n'ont plus ni l'IKS01A2 ni l'IKS01A3. Le capteur doit échantillonner à **fréquence fixe** : NanoEdge attend des signaux de longueur
  et de cadence constantes.
- À vérifier : selon sa version, NanoEdge AI Studio sait générer lui-même un firmware de collecte pour
  certaines cartes et capteurs MEMS de ST, ce qui accélère le démarrage.

# Autre carte d'extension : un microphone (X-NUCLEO-CCA02M2)

Matériel : NUCLEO-L476RG + une carte de microphones MEMS numériques. Ni l'IKS01A2 ni l'IKS01A3 n'ont de
microphone.

| Carte | Microphone | Avec la NUCLEO-L476RG |
|---|---|---|
| **X-NUCLEO-CCA02M2** (recommandée) | 2 × **MP34DT06J** (numériques, sortie PDM), jusqu'à 4 | **Prise en charge par ST** : pack **X-CUBE-MEMSMIC1**, exemple *Microphones_Streaming* ; le L476 lit les micros avec son périphérique **DFSDM** |
| X-NUCLEO-IKS02A1 | **IMP34DT05** (numérique, PDM), avec un accéléromètre + gyroscope ISM330DHCX | Compatibilité du microphone avec la L476RG **non confirmée** par ST : à vérifier avant de la choisir |

NanoEdge AI marche bien sur des **sons courts et typés** (moins d'une seconde) : une sonnerie, un bip, des
coups, un bruit de machine. Il est beaucoup moins à l'aise avec la **parole** : les voix varient trop d'une
personne à l'autre pour un hackathon.

**Le point clé** : on n'envoie pas le son brut à NanoEdge. À 16 kHz, une seconde fait 16 000 valeurs, alors
que ST conseille des signaux de 16 à 4096 points par axe. Le STM32 calcule d'abord un petit
**spectrogramme** (l'énergie dans quelques dizaines de bandes de fréquence, tranche de temps par tranche de
temps), et c'est lui qui part vers NanoEdge, comme les 6 courbes de la baguette.

## 🛟 Assistance à la personne

### 17. Sons de la maison pour une personne malentendante (N-classes)
- La carte écoute la pièce et signale par une LED (ou une vibration, un message) : `sonnette`, `alarme`
  (détecteur de fumée, réveil), `frappe` (on frappe à la porte), `applaudissement` (deux claquements de
  mains pour appeler), plus une classe **`autre`** (voix, musique, pas, vaisselle) à ignorer.
- Utile, facile à montrer (on sonne, la LED s'allume) et des classes nettement différentes : son tenu,
  impulsions, bruit large bande.
- Plan de développement détaillé plus bas (« Plan détaillé : Sons de la maison »).

## 🔧 Maintenance prédictive

### 18. Une machine qui sonne faux (détection d'anomalie, apprentissage sur la carte)
- Carte posée près d'un ventilateur, d'une pompe d'aquarium ou d'une imprimante : elle **apprend seule le
  bruit normal**, puis signale un changement (obstacle dans les pales, filtre bouché, roulement usé).
- Le pendant sonore du ventilateur (10), et le même principe que la variante détection d'anomalie de la
  Sentinelle : pas de collecte préalable des défauts.

## 🎮 Démo ludique

### 19. Serrure à rythme (N-classes)
- Reconnaître un rythme de claquements de mains ou de coups sur une porte (« toc… toc-toc ») pour « ouvrir ».
- Le pendant sonore du toc-toc secret (15) : la carte n'a pas besoin de toucher la porte.

À éviter en hackathon : la reconnaissance de mots (« oui », « non », « allume »), faisable en principe mais
qui demande énormément de données pour un résultat souvent décevant.

## Plan détaillé : Sons de la maison (17)

La démarche est celle de la baguette : un **déclenchement** sur un événement (ici, un son plus fort que le
bruit de fond), une **fenêtre** de longueur fixe avec un peu d'avance gardée en mémoire, une classe
**`autre`** pour le rejet. Ce qui change, c'est le prétraitement : un spectrogramme au lieu de courbes.

### 1. Le matériel
- NUCLEO-L476RG + **X-NUCLEO-CCA02M2** ; un seul des deux microphones suffit.
- Partir de l'exemple **Microphones_Streaming** du pack **X-CUBE-MEMSMIC1** pour la NUCLEO-L476RG, qui sait
  déjà acquérir le son (DFSDM, DMA) : c'est l'équivalent de `ST-exemple/` pour ce projet. L'essayer tel
  quel d'abord (il envoie le son au PC par USB, à écouter avec Audacity).
- Pour la collecte, des sons reproductibles : sonnerie et alarme jouées par un téléphone ou une enceinte à
  volume modéré, vraies frappes et vrais claquements de mains, plusieurs personnes et plusieurs distances.

### 2. Concevoir le signal (le point clé)

| Choix | Valeur proposée | Pourquoi |
|---|---|---|
| Échantillonnage | 16 kHz, 16 bits, un microphone | Assez pour sonneries et bips (quelques kHz), et peu de calcul |
| Tranche de temps | 512 échantillons = 32 ms, FFT de 512 points | Le L476 (Cortex-M4 avec FPU) en fait 32 par seconde sans peine |
| Bandes | **32 bandes** de fréquence, plus étroites dans les graves (échelle « mel » ou logarithmique), énergie en dB | Résume chaque tranche en 32 nombres, à la manière de l'oreille |
| Fenêtre | **32 tranches ≈ 1 s** | La durée d'un son court ; une alarme continue remplit simplement la fenêtre |
| Signal | 32 tranches × 32 bandes = **1024 valeurs**, tranche après tranche | 32 points par axe, une puissance de 2 comme le conseille ST |
| Déclenchement | énergie d'une tranche > bruit de fond (moyenne glissante) + ~15 dB ; 4 tranches gardées d'avant (~130 ms) | Signaux **alignés sur le début du son**, comme les gestes de la baguette |
| Mise à l'échelle | dB ramenés entre 0 et 100, le maximum du signal à 100 | Insensible au volume et à la distance : le modèle apprend la **forme** du son |

**Classes** : `sonnette`, `alarme`, `frappe`, `applaudissement`, plus **`autre`**, et un seuil de confiance
comme `WAND_MIN_CONFIDENCE` dans la baguette.

### 3. Le firmware, sur le modèle de la baguette

Ajouter des fichiers à l'exemple de ST, sans modifier les siens :

| Fichier | Rôle |
|---|---|
| `app_config.h` | `APP_MODE` (0 collecte, 1 reconnaissance), fréquence, tailles, seuils |
| `audio_in.c` | Récupère les échantillons de l'exemple ST (demi-tampons DMA) et les range par tranches de 512 |
| `spectro.c` | FFT, énergie des 32 bandes, dB : **code portable, testé sur PC** avec des fichiers WAV |
| `sound_preproc.c` | Bruit de fond, déclenchement, pré-déclenchement, fenêtre de 32 tranches, mise à l'échelle : la logique du `signal.c` du parcours Baguette (`mems_template/exemples/baguette/`) |
| `sound_ai.c` | Appel NanoEdge (`neai_classification`) : copie de `mems_ai.c` (gabarit MEMS) |
| `app.c` | Mode 0 : une ligne CSV par son détecté, « # En attente… » sinon. Mode 1 : `SON sonnette 92%  (…)`, LED |

### 4. La collecte, avec l'outil commun du dépôt

Un profil suffit, sans nouveau code Python. L'affichage **grille** de l'outil montre le spectrogramme comme
une image 32 × 32 (une ligne par tranche de temps, une colonne par bande) : on voit d'un coup d'œil le bip
régulier d'une alarme ou les impulsions d'une frappe.

```json
{
  "nom": "Sons de la maison",
  "classes": ["sonnette", "alarme", "frappe", "applaudissement", "autre"],
  "longueur": 1024,
  "affichage": {"type": "grille", "taille": 32, "trames": 1, "min": 10},
  "valeur_max": 100,
  "par_passe": 50,
  "attente": "En attente"
}
```

Viser **150 à 300 sons par classe**, en plusieurs séances, avec plusieurs sources (téléphones, enceintes,
vraies portes), distances et pièces. Garder une passe par classe pour la validation (`--out test`).

### 5. Le Studio
- Projet **N-Class classification**, cible STM32L476RG, capteur **Generic, 32 axes**, 32 points par axe.
- Benchmark, matrice de confusion (souvent `frappe` / `applaudissement`), validation sur les fichiers de test.
- Compiler avec Float ABI **hard** et FPU **fpv4-sp-d16**, puis intégrer `NanoEdgeAI.h` et `libneai.a`.

**Variante 18 (machine qui sonne faux)** : le même spectrogramme, mais calculé en continu (une fenêtre par
seconde, sans déclenchement), et un projet **Anomaly detection** : la carte apprend le bruit normal au
démarrage, comme la variante détection d'anomalie de la Sentinelle.

### 6. Planning indicatif pour le hackathon
1. **Matin** : exemple Microphones_Streaming de ST essayé (son écouté dans Audacity), puis niveau sonore
   affiché sur l'UART.
2. Spectrogramme et déclenchement ; collecte qui marche avec l'outil commun.
3. **Midi** : collecte des 5 classes, benchmark.
4. **Après-midi** : intégration, reconnaissance en direct, réglage des seuils.
5. **Bonus** : notification sur le PC ou le téléphone, ou une vibration pour la personne malentendante.

### Pièges à connaître
- **Conflits avec la librairie NanoEdge** : `libneai.a` contient déjà des fonctions `arm_…` de la CMSIS-DSP
  (FFT notamment). Ajouter en plus la CMSIS-DSP au projet peut provoquer des symboles en double à l'édition
  de liens : à vérifier tôt, avec une première librairie NanoEdge quelconque.
- **Sons trop longs ou trop lents** : une sonnerie à deux tons de plus d'une seconde est coupée. Allonger
  la fenêtre (64 tranches) si besoin, et revoir `longueur`.
- **Saturation** : un claquement de mains tout près du micro sature ; garder une distance minimale et
  vérifier que le spectrogramme ne « plafonne » pas.
- **Bruits parasites** : ronflement du secteur (50 Hz), ventilateur du PC, écho de la pièce. Les mettre dans
  `autre`, et collecter dans la pièce de la démonstration.
- **Vie privée** : rien n'est enregistré ni envoyé, seul un spectrogramme de 1 s est calculé sur la carte,
  puis oublié. C'est un bon argument à présenter.
