# City · Guide en français

[Retour au README](../README.md) · [English](guide.en.md)

Fermez la fenêtre ou choisissez **Quitter** pour arrêter City. La touche <kbd>Échap</kbd> reste sans effet.

<sub>🌅 La bannière est une illustration conceptuelle générée par IA. La scène représentée ne s’affiche pas dans la fenêtre.</sub>

### 🍎 Prérequis sur Mac avec puce Apple

Apple Clang, SDK macOS, CMake 4.2+, Ninja et Git.

> [!NOTE]
> 🌐 Une connexion Internet est nécessaire au premier téléchargement de SDL3.

### 🛠️ Avec CLion

1. Ouvrez le dossier du dépôt et sélectionnez une chaîne de compilation avec **Apple Clang**, **CMake** et **Ninja**.
2. Attendez la fin de la configuration et du téléchargement de SDL3.
3. Choisissez le profil **Debug** et lancez la cible `city`.

## Commandes de compilation

Depuis la racine du dépôt, avec CMake 4.2+, Ninja et Git.

## Debug

```sh
cmake -S . -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build/debug --target city
./build/debug/city
```

## Release

```sh
cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/release --target city
./build/release/city
```

## ASan

**AddressSanitizer** détecte notamment les accès hors limites et les accès à une zone mémoire déjà libérée.

En Debug, AddressSanitizer est activé par défaut avec les pilotes GCC et Clang de style GNU. Il est désactivé avec MSVC, clang-cl et en Release.

Pour modifier le réglage en **Debug**, ajoutez l’option à la commande de configuration ou au profil CMake de CLion, puis recompilez.

- 🟠 `-DCITY_ENABLE_ASAN=OFF` désactive AddressSanitizer.
- 🟢 `-DCITY_ENABLE_ASAN=ON` le réactive sur les compilateurs compatibles.

> [!TIP]
> CMake conserve ce choix dans le dossier de compilation.

## Architecture et fonctionnement

Le jeu configure la fenêtre et la fréquence de la boucle, puis appelle [`engine::run`](../engine/src/engine.cpp). Le moteur gère le cycle de vie de SDL3 et la boucle d’événements.

```mermaid
flowchart TD
    city["city · main()"] --> engine["engine::run"]
    engine --> timer["core::clock"]
    engine --> pacer["core::frame_pacer"]
    engine --> window["window"]
    engine --> context["sdl_context"]
    window --> native["window::native_window"]
    window -->|événements| sdl["SDL3"]
    native --> sdl
    context --> sdl

    classDef game fill:#73174b,stroke:#ff80b5,color:#fff
    classDef core fill:#30255c,stroke:#c6a9ff,color:#fff
    classDef platform fill:#07524e,stroke:#53dfcf,color:#fff
    classDef timing fill:#543149,stroke:#ffbd81,color:#fff
    class timer,pacer timing
    class city game
    class engine,window,native,context core
    class sdl platform
```

### ⚙️ Cibles [CMake](../CMakeLists.txt)

| Cible | Type | Rôle |
| :--- | :--- | :--- |
| 🎮 `city` | Exécutable | Configure la fenêtre et la fréquence cible, puis lance le moteur. |
| ⚙️ `engine` | Bibliothèque statique | Expose `engine::run` et gère SDL3 en interne. |
| 🎛️ `city_options` | Interface | Partage les avertissements et les options d’AddressSanitizer entre `city` et `engine` sans produire de binaire. |

### ⏱️ Cadence de la boucle

Dans [`game/main.cpp`](../game/main.cpp), `target_frequency = 30` fixe un intervalle cible de **33,33 ms** entre deux débuts d’itération. Le temps de traitement des événements est inclus dans cet intervalle. La cadence réelle dépend de la charge et du réveil du fil par le système.

<img src="assets/panels/fr/timing.svg" alt="Exemple à 30 Hz avec 8 ms de travail et 25,33 ms avant la prochaine échéance." width="100%">

### Une itération de la boucle moteur

<img src="assets/panels/fr/loop.svg" alt="clock.tick() mesure le temps écoulé. Si process_events(window) signale une fermeture, le moteur détruit la fenêtre puis arrête SDL. Sinon, il appelle update(elapsed_time), puis pacer.wait() avant la mesure suivante." width="100%">

1. 🎛️ **Configuration** — Dans [`game/main.cpp`](../game/main.cpp), le jeu renseigne les quatre champs de [`engine::engine_config`](../engine/include/engine/engine.hpp). Le titre doit pointer vers une chaîne UTF-8 terminée par un caractère nul et valide pendant tout l’appel. La largeur et la hauteur doivent être strictement positives. Le régulateur rejette toute fréquence inférieure à 1 Hz ou trop élevée pour la résolution de l’horloge.

2. 🚀 **Démarrage** — Le jeu appelle `engine::run` sur le fil d’exécution principal et laisse au moteur l’usage exclusif de SDL. Le moteur valide la fréquence avant d’initialiser SDL. Il crée ensuite la fenêtre, vérifie son identifiant et appelle `pacer.reset()` pour exclure le démarrage de la première période.

3. ⏱️ **Mesure du temps** — Au début de chaque itération, [`clock::tick()`](../engine/src/core/clock.cpp) mesure la durée écoulée depuis l’appel précédent avec `std::chrono::steady_clock`. La première mesure commence après la création de la fenêtre.

4. 🎮 **Événements** — `process_events()` appelle [`window::poll_event()`](../engine/src/platform/window.cpp) jusqu’à ce que la file soit vide (`none`). Il passe à l’événement suivant si le résultat vaut `ignored`. Dès qu’une demande de fermeture de la fenêtre ou de l’application est détectée (`close_requested`), la boucle se termine sans appeler `update()` ni `pacer.wait()`.

5. 🔄 **Simulation** — [`update(elapsed_time)`](../engine/src/engine.cpp) reçoit le temps écoulé en secondes. Le type `delta_time` est un alias de `std::chrono::duration<double>`. La fonction est encore vide.

6. 🌙 **Régulation** — [`frame_pacer::wait()`](../engine/src/core/frame_pacer.cpp) utilise `std::this_thread::sleep_until` pour attendre la prochaine échéance sans attente active. Si l’échéance suivante est déjà dépassée, le régulateur repart de l’heure courante pour éviter d’enchaîner les itérations en retard.

7. 🏁 **Arrêt** — Le moteur détruit la fenêtre avant d’arrêter SDL. Après une fermeture normale, `engine::run` renvoie `true` et `main()` renvoie `EXIT_SUCCESS`. En cas d’exception standard, le moteur écrit un diagnostic sur la sortie d’erreur standard et renvoie `false`. Le jeu se termine alors avec `EXIT_FAILURE`.

```text
city/
├── engine/
│   ├── include/engine/         # Interface publique du moteur
│   │   └── engine.hpp
│   └── src/
│       ├── engine.cpp          # Coordination de l’application
│       ├── core/
│       │   ├── clock.hpp
│       │   ├── clock.cpp
│       │   ├── frame_pacer.hpp
│       │   └── frame_pacer.cpp
│       └── platform/
│           ├── window.hpp      # Interface interne de la fenêtre
│           ├── window.cpp
│           └── sdl/
│               ├── sdl_context.hpp
│               └── sdl_context.cpp
├── game/
│   └── main.cpp                # Configuration et point d’entrée du jeu
├── docs/
│   ├── guide.fr.md
│   ├── guide.en.md
│   └── assets/
│       ├── city_banner.png         # Bannière du projet
│       ├── panels/                 # Encarts du README
│       └── headers/                # Titres et badges du README
├── CMakeLists.txt
├── LICENSE
├── README.md
└── README.en.md
```

## Contribuer

Limitez chaque contribution à un objectif précis. Lorsque c’est pertinent, indiquez comment vous avez vérifié la compilation ou le fonctionnement de l’application.

Utilisez snake_case, des identifiants anglais et des commentaires en français. Gardez les deux README synchronisés. Dans `game/main.cpp`, la configuration utilise `constexpr` et les initialiseurs désignés. Les classes `window` et `sdl_context` interdisent la copie et le déplacement.
