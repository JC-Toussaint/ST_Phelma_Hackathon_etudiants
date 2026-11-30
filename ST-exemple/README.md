# ST-exemple : les projets de référence de ST

Les gabarits du dépôt partent de trois projets STM32CubeIDE fournis par ST pour la **NUCLEO-L476RG**, rangés
ici **zippés** :

| Zip | Carte d'extension | Ce que fait le projet | Gabarit qui en part |
|---|---|---|---|
| `NUCLEO_L476RG_TOF_VL53L5A1.zip` | X-NUCLEO-53L5A1 (capteur ToF VL53L5CX, 8×8 zones) | Projet fourni par ST pour le hackathon : collecte des distances pour NanoEdge AI, puis classification | `tof_template/` |
| `NUCLEO_L476RG_IKS01A2.zip` | X-NUCLEO-IKS01A2 (accéléromètre + gyroscope LSM6DSL…) | Application **DataLogTerminal** de X-CUBE-MEMS1 9.6.0 : affiche les mesures de tous les capteurs | `mems_template/` (projet IKS01A2) |
| `NUCLEO_L476RG_IKS01A3.zip` | X-NUCLEO-IKS01A3 (accéléromètre + gyroscope LSM6DSO…) | DataLogTerminal de X-CUBE-MEMS1 11.2.0 | `mems_template/` (projet IKS01A3) |

Pour essayer un de ces projets tel quel : le décompresser **à la racine du dépôt** (le dossier est alors
ignoré par git, voir `.gitignore`), puis l'importer dans STM32CubeIDE par *File > Import > General >
Existing Projects into Workspace* (voir [`CUBEIDE_IMPORT.md`](../CUBEIDE_IMPORT.md)). Le détail de ce que
chaque gabarit a changé est dans son `DIFFERENCES_ST.md`.

## Logiciels et matériel

- **STM32CubeIDE**, pour compiler et flasher :
  [st.com/stm32cubeide](https://www.st.com/en/development-tools/stm32cubeide.html#get-software)
- **NanoEdge AI Studio**, qui génère la librairie d'IA :
  [stm32ai.st.com/download-nanoedgeai](https://stm32ai.st.com/download-nanoedgeai/) (remplir le formulaire,
  installer à réception du courriel et entrer la licence qu'il contient).
- Un terminal série, par exemple **Tera Term** :
  [github.com/TeraTermProject/teraterm/releases](https://github.com/TeraTermProject/teraterm/releases)
- Carte NUCLEO-L476RG avec capteur ToF : kit
  [P-NUCLEO-53L5A1](https://www.st.com/content/st_com/en/products/evaluation-tools/product-evaluation-tools/imaging-evaluation-boards/p-nucleo-53l5a1.html) ;
  ou une carte X-NUCLEO-IKS01A2 / IKS01A3 pour les projets accéléromètre.

Les trois projets parlent au PC par le port COM virtuel du ST-LINK, à **115200 bauds** (8 bits, sans
parité, 1 bit de stop).

---

## 1. Projet ToF : `NUCLEO_L476RG_TOF_VL53L5A1`

Le code de l'exemple est dans `X-CUBE-TOF1/App/app_x-cube-tof1.c`. Ses réglages sont des `#define`, lignes
63 à 69 :

```c
#define SUCCESSIVE_MATRIX	8		/* nombre de matrices consécutives par signal : puissance de 2 de 1 à 64 */
#define MATRIX_RESOLUTION	64		/* 64 pour 8x8, 16 pour 4x4 */
#define AXES			1		/* 1 (distances) */
#define NEAI_BUFFER_SIZE	SUCCESSIVE_MATRIX * MATRIX_RESOLUTION * AXES
#define MIN_THRESHOLD		100		/* distance minimale détectée, en mm (40 à 4000) */
#define MAX_THRESHOLD		400		/* distance maximale détectée, en mm (40 à 4000) */
#define NEAI_MODE		1		/* 0 = collecte des données, 1 = classification NanoEdge AI */
```

- **`NEAI_MODE`** : le projet est livré à **`1`** (classification). Le mettre à **`0`** pour collecter les
  données du capteur, puis à `1` une fois votre librairie intégrée.
- **`SUCCESSIVE_MATRIX`** : `1` pour une acquisition statique (1 signal = 1 matrice de distances) ; une
  puissance de 2 pour une acquisition dynamique (1 signal = plusieurs matrices consécutives). Les matrices
  arrivent à **15 Hz** : en tenir compte pour couvrir la durée du phénomène à classer.
- **`MIN_THRESHOLD`, `MAX_THRESHOLD`** : l'intervalle de distances surveillé. 40 mm au minimum ; 4000 mm au
  maximum en théorie, mais sous une forte lumière la portée peut descendre à 1500 mm. L'ajuster au projet :
  l'angle de vue du capteur et la zone à surveiller fixent la bonne distance.

**En collecte** (`NEAI_MODE 0`), une cible entre `MIN_THRESHOLD` et `MAX_THRESHOLD` déclenche une ligne de
**512 distances séparées par des espaces** (8 matrices 8×8 consécutives) ; une zone hors de l'intervalle
vaut `0.0`. **En classification**, la carte affiche le nom de la classe reconnue.

**Intégrer une librairie NanoEdge AI** (onglet *Deployment* du Studio) : remplacer
- `NanoEdgeAI.h` dans **`Inc/`** ;
- `libneai.a` dans **`Src/`**.

La librairie est déjà déclarée dans les propriétés du projet (`-lneai`) : il suffit de recompiler. La
librairie livrée est un modèle de ST qui attend 512 valeurs : la taille du signal de votre librairie doit
correspondre à `NEAI_BUFFER_SIZE`.

## 2. Projets accéléromètre : `NUCLEO_L476RG_IKS01A2` et `NUCLEO_L476RG_IKS01A3`

Application **DataLogTerminal** du pack X-CUBE-MEMS1, générée pour la NUCLEO-L476RG. Le code est dans
`MEMS/App/app_mems.c`.

- Au démarrage, la carte liste les capteurs trouvés et leurs capacités (cadence et pleine échelle maximales).
- Ensuite, elle affiche en boucle les mesures de tous les capteurs de la carte d'extension, en texte :
  `ACC_X[0]: 12, ACC_Y[0]: -8, ACC_Z[0]: 1003` (accélération en mg), puis gyroscope, magnétomètre,
  température, humidité, pression.
- Ce texte n'est pas au format attendu par NanoEdge AI Studio (une ligne CSV par signal) : c'est le rôle
  des projets Baguette magique et Table qui écoute, qui partent de ces applications.
- Le bouton bleu B1 est lu, mais n'a pas d'effet dans l'exemple.

| Zip | Carte | Capteurs | Pack X-CUBE-MEMS1 |
|---|---|---|---|
| `NUCLEO_L476RG_IKS01A2.zip` | X-NUCLEO-**IKS01A2** | LSM6DSL (accéléro + gyro), LSM303AGR (accéléro + magnéto), HTS221, LPS22HB | **9.6.0**, dernière version qui prend en charge la carte (retirée en 10.0.0) |
| `NUCLEO_L476RG_IKS01A3.zip` | X-NUCLEO-**IKS01A3** | LSM6DSO (accéléro + gyro), LIS2DW12, LIS2MDL, LPS22HH, HTS221, STTS751 | **11.2.0**, dernière version qui prend en charge la carte (retirée en 12.0.0) |

**Pour les régénérer** : installer la bonne version du pack ; dans *Select Components* (Alt+O), choisir
cette version **avant** de cocher *Board Extension* (la carte) et *Device → Application*
(`IKSxxxx_DataLogTerminal`) ; cocher les deux cases dans *Middleware and Software Packs → X-CUBE-MEMS1* ;
dans *Platform Settings* : BUS IO driver → I2C1 (PB8/PB9, Fast Mode), BSP USART → USART2, BSP LED → PA5,
BSP BUTTON → PC13 (ces broches doivent être configurées avant).

---

> Ce README remplace celui que ST avait fourni pour le hackathon, qui décrivait un projet
> « NUCLEO_F401RE_TOF_VL53L5A1 », renvoyait à des images absentes, donnait `NEAI_MODE 0` comme valeur livrée et plaçait la
> librairie dans `Core/`. Le projet ToF contient aussi son propre README, en anglais
> (`NUCLEO_L476RG_TOF_VL53L5A1/README.md`).

Liens utiles :
- [ST Edge AI Suite](https://www.st.com/content/st_com/en/st-edge-ai-suite.html)
- [Wiki NanoEdge AI](https://wiki.st.com/stm32mcu/wiki/Category:NanoEdgeAI)
