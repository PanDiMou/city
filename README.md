<a name="city"></a>

<p align="right"><a href="README.en.md"><img src="docs/assets/headers/switch_en.svg" alt="English" width="122" height="30"></a></p>

<img src="docs/assets/city_banner.png" alt="City — Du bitume au code source" width="100%">
<a href="LICENSE"><img src="docs/assets/panels/fr/intro.svg" alt="Une application libre en C++20 avec son propre moteur · C++20 · SDL 3.4.22 · CMake 4.2+ · Ninja · MIT" width="100%"></a>

<p align="center"><a href="#demarrage"><img src="docs/assets/panels/fr/nav_0.svg" alt="01  /  Démarrage" width="21%"></a>
<a href="#architecture"><img src="docs/assets/panels/fr/nav_1.svg" alt="02  /  Architecture" width="21%"></a>
<a href="#memoire"><img src="docs/assets/panels/fr/nav_2.svg" alt="03  /  Mémoire" width="21%"></a>
<a href="#contribuer"><img src="docs/assets/panels/fr/nav_3.svg" alt="04  /  Contribuer" width="21%"></a></p>

<img src="docs/assets/panels/fr/overview.svg" alt="FENÊTRE 1280 × 720 · BOUCLE CIBLE 30 Hz · INTERVALLE CIBLE 33,33 ms" width="100%">
<a href="docs/guide.fr.md"><img src="docs/assets/panels/fr/welcome.svg" alt="La fenêtre de City Fermez la fenêtre ou choisissez Quitter pour arrêter City. La touche Échap reste sans effet. La bannière est une illustration créée par IA. La scène représentée ne figure pas dans la fenêtre. Guide en texte  ↗" width="100%"></a>

<a name="demarrage"></a>
<img src="docs/assets/headers/start.svg" alt="01 · Démarrer City" width="100%">
<img src="docs/assets/panels/fr/mac.svg" alt="Mac avec puce Apple Installez Xcode ou les Command Line Tools. La première configuration nécessite une connexion Internet pour télécharger SDL3. " width="100%">
<img src="docs/assets/panels/fr/setup.svg" alt="Apple Clang — SDK macOS via Xcode ou les Command Line Tools · Compilation — CMake 4.2+   /   Ninja   /   Git · SDL 3.4.22 — Téléchargé par CMake à la première configuration" width="100%">
<img src="docs/assets/panels/fr/ide.svg" alt="CLion 01   Ouvrir Ouvrez le dossier du dépôt dans CLion. 02   Configurer Sélectionnez Apple Clang, CMake et Ninja. Attendez la fin de la configuration. 03   Lancer Choisissez le profil Debug et lancez la cible city. " width="100%">

<details><summary><img src="docs/assets/panels/fr/debug.svg" alt="Debug · cmake -S . -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug · cmake --build build/debug --target city · ./build/debug/city" width="100%"></summary>

```sh
cmake -S . -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build/debug --target city
./build/debug/city
```

</details>

<details><summary><img src="docs/assets/panels/fr/release.svg" alt="Release · cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release · cmake --build build/release --target city · ./build/release/city" width="100%"></summary>

```sh
cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/release --target city
./build/release/city
```

</details>

<a name="architecture"></a>
<img src="docs/assets/headers/architecture.svg" alt="02 · Architecture du moteur" width="100%">
<a href="engine/src/engine.cpp"><img src="docs/assets/panels/fr/flow.svg" alt="Le jeu appelle engine::run qui gère le temps, la fenêtre et SDL3." width="100%"></a>
<a href="CMakeLists.txt"><img src="docs/assets/panels/fr/targets.svg" alt="Cibles CMake city Exécutable qui configure la fenêtre et la cadence. engine Bibliothèque statique qui expose engine::run et gère SDL3 en interne. city_options Cible INTERFACE qui partage les avertissements et les options de diagnostic sans produire de binaire. CMakeLists.txt  ↗" width="100%"></a>
<a href="game/main.cpp"><img src="docs/assets/panels/fr/rate.svg" alt="Cadence de la boucle Avec target_frequency = 30, chaque itération dispose de 33,33 ms, traitement des événements compris. La cadence réelle dépend de la charge et du réveil du fil par le système. game/main.cpp  ↗" width="100%"></a>
<img src="docs/assets/panels/fr/timing.svg" alt="Exemple à 30 Hz avec 8 ms de travail et 25,33 ms avant la prochaine échéance." width="100%">

<details>
<summary><img src="docs/assets/panels/fr/steps.svg" alt="Le cycle du moteur Configuration, démarrage, mesure du temps, événements, régulation et arrêt. Déplier  ↓" width="100%"></summary>

<img src="docs/assets/panels/fr/lifecycle.svg" alt="Les six étapes Configuration Dans game/main.cpp, le jeu renseigne les quatre champs de engine::engine_config. Le titre doit pointer vers une chaîne UTF-8 terminée par un caractère nul et valide pendant tout l’appel. La largeur et la hauteur doivent être strictement positives. Le régulateur rejette toute fréquence inférieure à 1 Hz ou trop élevée pour la résolution de l’horloge. Démarrage Le jeu appelle engine::run sur le fil d’exécution principal et laisse au moteur l’usage exclusif de SDL. Le moteur initialise la vidéo, crée la fenêtre et vérifie son identifiant. Mesure du temps Au début de chaque itération, clock::tick() mesure la durée écoulée depuis l’appel précédent avec std::chrono::steady_clock. La première mesure commence après la création de la fenêtre. Événements process_events() appelle window::poll_event() jusqu’à ce que la file soit vide (none). Il passe à l’événement suivant si le résultat vaut ignored. Dès qu’une demande de fermeture de la fenêtre ou de l’application est détectée (close_requested), la boucle se termine sans attendre la prochaine échéance. Régulation frame_pacer::wait() utilise std::this_thread::sleep_until pour attendre la prochaine échéance sans attente active. Si l’échéance suivante est déjà dépassée, le régulateur repart de l’heure courante pour éviter d’enchaîner les itérations en retard. Arrêt Le moteur détruit la fenêtre avant d’arrêter SDL. Après une fermeture normale, engine::run renvoie true et main() renvoie EXIT_SUCCESS. En cas d’exception standard, le moteur écrit un diagnostic sur la sortie d’erreur standard et renvoie false. Le jeu se termine alors avec EXIT_FAILURE. " width="100%">

</details>

<p align="center"><a href="engine/include/engine/engine.hpp"><img src="docs/assets/panels/fr/config.svg" alt="engine.hpp" width="21%"></a>
<a href="engine/src/core/clock.cpp"><img src="docs/assets/panels/fr/clock.svg" alt="clock.cpp" width="21%"></a>
<a href="engine/src/core/frame_pacer.cpp"><img src="docs/assets/panels/fr/pacer.svg" alt="frame_pacer.cpp" width="21%"></a>
<a href="engine/src/platform/window.cpp"><img src="docs/assets/panels/fr/window.svg" alt="window.cpp" width="21%"></a></p>

<details>
<summary><img src="docs/assets/panels/fr/layout.svg" alt="Arborescence" width="100%"></summary>

<img src="docs/assets/panels/fr/tree.svg" alt="city/ ├── engine/ │   ├── include/engine/         # Interface publique du moteur │   │   └── engine.hpp │   └── src/ │       ├── engine.cpp          # Coordination de l’application │       ├── core/ │       │   ├── clock.hpp │       │   ├── clock.cpp │       │   ├── frame_pacer.hpp │       │   └── frame_pacer.cpp │       └── platform/ │           ├── window.hpp      # Interface interne de la fenêtre │           ├── window.cpp │           └── sdl/ │               ├── sdl_context.hpp │               └── sdl_context.cpp ├── game/ │   └── main.cpp                # Configuration et point d’entrée du jeu ├── docs/ │   ├── guide.fr.md │   ├── guide.en.md │   └── assets/ │       ├── city_banner.png         # Bannière du projet │       ├── panels/                 # Encarts du README │       └── headers/                # Titres et badges du README ├── CMakeLists.txt ├── LICENSE ├── README.md └── README.en.md" width="100%">

</details>

<a name="memoire"></a>
<img src="docs/assets/headers/memory.svg" alt="03 · Diagnostic mémoire" width="100%">
<img src="docs/assets/panels/fr/asan.svg" alt="AddressSanitizer ASan détecte notamment les accès hors limites et les accès à une zone mémoire déjà libérée. " width="100%">
<img src="docs/assets/panels/fr/diagnostics.svg" alt="Debug · ASan — Activé par défaut avec Apple Clang, GCC et Clang¹ · Debug · MSVC — MSVC et clang-cl utilisent /W4 sans ASan · Release — ASan désactivé pour tous les compilateurs" width="100%">

<details><summary><img src="docs/assets/panels/fr/flags.svg" alt="Réglages Debug ¹ Les options ASan concernent les compilateurs utilisant la syntaxe GCC. Ajoutez une option au profil CLion ou à la configuration CMake et recompilez. CMake conserve ce choix. Désactiver -DCITY_ENABLE_ASAN=OFF Réactiver -DCITY_ENABLE_ASAN=ON Options à copier  ▾" width="100%"></summary>

**Désactiver ASan**

```sh
cmake -S . -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCITY_ENABLE_ASAN=OFF
cmake --build build/debug --target city
```

**Réactiver ASan**

```sh
cmake -S . -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCITY_ENABLE_ASAN=ON
cmake --build build/debug --target city
```

</details>

<a name="contribuer"></a>
<img src="docs/assets/headers/contribute.svg" alt="04 · Contribuer" width="100%">
<img src="docs/assets/panels/fr/rules.svg" alt="Conventions de code Limitez chaque contribution à un objectif précis. Indiquez comment vous avez vérifié la compilation ou le comportement du jeu. Gardez les deux README synchronisés. " width="100%">
<img src="docs/assets/panels/fr/conventions.svg" alt="Nommage — snake_case pour le code, les fichiers et les cibles · Langues — Identifiants en anglais, commentaires en français · C++20 — constexpr, initialiseurs désignés et [[nodiscard]] · RAII — Gestion de la fenêtre native avec std::unique_ptr" width="100%">
<img src="docs/assets/panels/fr/ownership.svg" alt="Configuration et ressources Dans game/main.cpp, la configuration utilise constexpr et les initialiseurs désignés. Les classes window et sdl_context interdisent la copie et le déplacement. " width="100%">
<img src="docs/assets/panels/fr/signature.svg" alt="Du bitume au code source." width="100%">

<p align="center"><a href="https://github.com/PanDiMou"><img src="docs/assets/panels/fr/author.svg" alt="PanDiMou" width="21%"></a>
<a href="LICENSE"><img src="docs/assets/panels/fr/license.svg" alt="Licence MIT" width="21%"></a>
<a href="docs/guide.fr.md"><img src="docs/assets/panels/fr/guide.svg" alt="Guide texte" width="21%"></a>
<a href="#city"><img src="docs/assets/panels/fr/top.svg" alt="Haut de page ↑" width="21%"></a></p>
