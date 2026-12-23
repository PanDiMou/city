<a name="city"></a>

<p align="right">
  <a href="README.en.md"><img src="docs/assets/headers/switch_en.svg" alt="English" width="146" height="36"></a>
</p>

<p align="center">
  <img src="docs/assets/city_banner.png" alt="City — Du bitume au code source" width="100%">
</p>

<p align="center">
  <strong>🌴　City · Une application libre en C++20 avec son propre moteur　🌴</strong>
</p>

<p align="center">
  <img src="docs/assets/headers/stack.svg" alt="C++20 · SDL 3.4.22 · CMake 4.2+ · Ninja · Licence MIT" width="510">
</p>

<p align="center">
  <a href="#demarrage">🔑 Démarrage</a>　·
  <a href="#architecture">🏙️ Architecture</a>　·
  <a href="#memoire">🔍 Mémoire</a>　·
  <a href="#contribuer">🤝 Contribution</a>
</p>

---

City ouvre une fenêtre de **1280 × 720** et attend les événements SDL3. Pour quitter, fermez la fenêtre ou utilisez la commande **Quitter** de l’application. La touche <kbd>Échap</kbd> reste sans effet.

<sub>🌅 La bannière est une illustration conceptuelle générée par IA. La scène représentée ne s’affiche pas dans la fenêtre.</sub>

<a name="demarrage"></a>

## ![01 · Démarrer City](docs/assets/headers/start.svg)

### 🍎 Prérequis sur Mac avec puce Apple

- **Apple Clang et le SDK macOS**, fournis par Xcode ou ses outils en ligne de commande.
- **CMake 4.2 ou version ultérieure**, **Ninja** et **Git**.

À la première configuration, CMake télécharge SDL 3.4.22. Une connexion Internet est nécessaire à cette étape.

### 🛠️ Avec CLion

1. Ouvrez le dossier du dépôt et sélectionnez une chaîne de compilation avec **Apple Clang**, **CMake** et **Ninja**.
2. Attendez la fin de la configuration et du téléchargement de SDL3.
3. Choisissez le profil **Debug** et lancez la cible `city`.

### ⌨️ Dans le terminal

Placez-vous à la racine du dépôt avec `cmake`, `ninja` et `git` accessibles dans le terminal.

🟢 **Debug**　·　Développement

```sh
cmake -S . -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build/debug --target city
./build/debug/city
```

<details>
<summary>🚀 <strong>Release</strong>　·　Version optimisée</summary>

```sh
cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/release --target city
./build/release/city
```

</details>

<a name="architecture"></a>

## ![02 · Architecture du moteur](docs/assets/headers/architecture.svg)

Le jeu configure la fenêtre et appelle [`engine::run`](engine/src/engine.cpp). Le moteur gère le cycle de vie de SDL3 et la boucle d’événements.

```mermaid
flowchart TD
    city["city · main()"] --> engine["engine::run"]
    engine --> window["window"]
    engine --> context["sdl_context"]
    window --> native["window::native_window"]
    window -->|événements| sdl["SDL3"]
    native --> sdl
    context --> sdl

    classDef game fill:#73174b,stroke:#ff80b5,color:#fff
    classDef core fill:#392875,stroke:#9db6ff,color:#fff
    classDef platform fill:#07524e,stroke:#53dfcf,color:#fff
    class city game
    class engine,window,native,context core
    class sdl platform
```

### ⚙️ Cibles [CMake](CMakeLists.txt)

| Cible | Type | Rôle |
| :--- | :--- | :--- |
| 🎮 `city` | Exécutable | Définit les paramètres de la fenêtre et appelle le moteur. |
| ⚙️ `engine` | Bibliothèque statique | Expose `engine::run` et gère SDL3 en interne. |
| 🎛️ `city_options` | Interface | Partage les avertissements et les options d’AddressSanitizer entre `city` et `engine` sans produire de binaire. |

<details>
<summary>🔄 <strong>De la création de la fenêtre à sa fermeture</strong></summary>

1. **Configuration** — Dans [`game/main.cpp`](game/main.cpp), le jeu renseigne les trois champs de [`engine::engine_config`](engine/include/engine/engine.hpp). Le titre doit pointer vers une chaîne UTF-8 terminée par un caractère nul et valide pendant tout l’appel. La largeur et la hauteur doivent être strictement positives.

2. **Démarrage** — Le jeu appelle `engine::run` sur le fil d’exécution principal et laisse au moteur l’usage exclusif de SDL. Le moteur initialise la vidéo, crée la fenêtre et vérifie son identifiant.

3. **Événements** — `window::wait_event()` attend un événement. La méthode renvoie `window_event::close_requested` si la demande de fermeture vise cette fenêtre ou si SDL signale que l’application doit quitter. Pour tout autre événement, elle renvoie `window_event::ignored` et la boucle reprend.

4. **Arrêt** — Le moteur détruit la fenêtre avant d’arrêter SDL. Après une fermeture normale, `engine::run` renvoie `true` et `main()` renvoie `EXIT_SUCCESS`. En cas d’exception standard, le moteur écrit un diagnostic sur la sortie d’erreur standard et renvoie `false`. Le jeu se termine alors avec `EXIT_FAILURE`.

</details>

<details>
<summary>📂 <strong>Arborescence du projet</strong></summary>

```text
city/
├── engine/
│   ├── include/engine/         # Interface publique du moteur
│   │   └── engine.hpp
│   └── src/
│       ├── engine.cpp          # Coordination de l’application
│       └── platform/
│           ├── window.hpp      # Interface interne de la fenêtre
│           ├── window.cpp
│           └── sdl/
│               ├── sdl_context.hpp
│               └── sdl_context.cpp
├── game/
│   └── main.cpp                # Configuration et point d’entrée du jeu
├── docs/assets/
│   ├── city_banner.png         # Bannière du projet
│   └── headers/                # Titres et badges du README
├── CMakeLists.txt
├── LICENSE
├── README.md
└── README.en.md
```

</details>

<a name="memoire"></a>

## ![03 · Diagnostic mémoire](docs/assets/headers/memory.svg)

**AddressSanitizer** détecte notamment les accès hors limites et les accès à une zone mémoire déjà libérée.

| Configuration | Comportement par défaut |
| :--- | :--- |
| Debug · Apple Clang, GCC ou Clang avec la syntaxe GCC | AddressSanitizer activé |
| Debug · MSVC ou clang-cl | Avertissements `/W4`, sans AddressSanitizer |
| Release · Tous les compilateurs | Sans AddressSanitizer, quelle que soit l’option choisie |

Pour modifier le réglage en **Debug**, ajoutez l’option à la commande de configuration ou au profil CMake de CLion, puis recompilez.

- `-DCITY_ENABLE_ASAN=OFF` désactive AddressSanitizer.
- `-DCITY_ENABLE_ASAN=ON` le réactive sur les compilateurs compatibles.

CMake conserve ce choix dans le dossier de compilation.

<a name="contribuer"></a>

## ![04 · Contribuer](docs/assets/headers/contribute.svg)

Limitez chaque contribution à un objectif précis. Lorsque c’est pertinent, indiquez comment vous avez vérifié la compilation ou le fonctionnement de l’application.

### ✍️ Conventions de code

- 🏷️ **Nommage** — Les identifiants C++, les fichiers sources et les cibles CMake du projet suivent la convention `snake_case`.
- 💬 **Langue** — Les identifiants sont en anglais et les commentaires du code en français. Gardez les deux versions du README à jour.
- 🧰 **C++20** — Le jeu utilise `constexpr` et les initialiseurs désignés pour configurer la fenêtre. L’attribut `[[nodiscard]]` signale les résultats à prendre en compte.
- 🛡️ **Gestion des ressources (RAII)** — `window` et `sdl_context` interdisent la copie et le déplacement. La classe privée `window::native_window` gère la fenêtre SDL avec `std::unique_ptr`.

---

<p align="center">
  <strong>🌴　Du bitume au code source.　🌊</strong><br>
  <sub>Créé par <a href="https://github.com/PanDiMou"><strong>PanDiMou</strong></a>　·　<a href="LICENSE">Licence MIT</a>　·　<a href="#city">Retour en haut ↑</a></sub>
</p>
