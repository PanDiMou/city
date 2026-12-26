<a name="city"></a>

<p align="right"><a href="README.en.md"><img src="docs/assets/headers/switch_en.svg" alt="English" width="122" height="30"></a></p>

<img src="docs/assets/city_banner.png" alt="City — Du bitume au code source" width="100%">

<a href="LICENSE"><img src="docs/assets/panels/fr/intro.svg" alt="Une application libre en C++20 avec son propre moteur · C++20 · SDL 3.4.22 · CMake 4.2+ · Ninja · MIT" width="100%"></a>

<p align="center"><a href="#demarrage"><img src="docs/assets/panels/fr/nav_0.svg" alt="01  /  Démarrage" width="21%"></a>
<a href="#architecture"><img src="docs/assets/panels/fr/nav_1.svg" alt="02  /  Architecture" width="21%"></a>
<a href="#memoire"><img src="docs/assets/panels/fr/nav_2.svg" alt="03  /  Mémoire" width="21%"></a>
<a href="#contribuer"><img src="docs/assets/panels/fr/nav_3.svg" alt="04  /  Contribuer" width="21%"></a></p>

<img src="docs/assets/panels/fr/overview.svg" alt="FENÊTRE 1280 × 720 · BOUCLE CIBLE 30 Hz · INTERVALLE CIBLE 33,33 ms" width="100%">

<a href="docs/guide.fr.md"><img src="docs/assets/panels/fr/welcome.svg" alt="La fenêtre de City Guide en texte  ↗ City ouvre une fenêtre de 1 280 × 720. Pour quitter, fermez la fenêtre ou choisissez Quitter. La touche Échap ne déclenche aucune action. La bannière est une illustration générée par IA. Le moteur ne dessine pas encore de scène dans la fenêtre." width="100%"></a>

<br>
<a name="demarrage"></a>
<img src="docs/assets/headers/start.svg" alt="01 · Démarrer City" width="100%">

<img src="docs/assets/panels/fr/mac.svg" alt="Mac avec puce Apple Installez Xcode ou les Command Line Tools pour obtenir Apple Clang et le SDK macOS. Lors de la première configuration, CMake utilise Git pour télécharger SDL3. Une connexion Internet est nécessaire." width="100%">

<img src="docs/assets/panels/fr/setup.svg" alt="Apple Clang Le SDK macOS est fourni avec Xcode ou les Command Line Tools. Compilation CMake 4.2 ou supérieur, Ninja et Git pour les commandes ci-dessous. SDL 3.4.22 CMake récupère la version release-3.4.22 avec FetchContent." width="100%">

<img src="docs/assets/panels/fr/ide.svg" alt="CLion 01   Ouvrir Ouvrez le dossier qui contient le fichier CMakeLists.txt de City. 02   Configurer Sélectionnez Apple Clang, CMake et Ninja dans la chaîne de compilation. Attendez la fin de la configuration de SDL3 et du projet. 03   Lancer Activez le profil Debug, sélectionnez la cible city et lancez-la." width="100%">

Depuis la racine du dépôt, avec CMake, Ninja et Git dans le `PATH`.

**🩷 Debug**

```sh
cmake -S . -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build/debug --target city
./build/debug/city
```

**🟠 Release**

```sh
cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/release --target city
./build/release/city
```

<br>
<a name="architecture"></a>
<img src="docs/assets/headers/architecture.svg" alt="02 · Architecture du moteur" width="100%">

<a href="engine/src/engine.cpp"><img src="docs/assets/panels/fr/flow.svg" alt="Le jeu appelle engine::run qui gère le temps, la fenêtre et SDL3." width="100%"></a>

<a href="CMakeLists.txt"><img src="docs/assets/panels/fr/targets.svg" alt="Cibles CMake CMakeLists.txt  ↗ city Exécutable qui configure la fenêtre et la cadence, puis appelle engine::run. engine Bibliothèque statique qui traite les événements et régule la boucle. Son interface publique ne dépend pas de SDL3. city_options Cible INTERFACE qui partage les avertissements et les options ASan entre city et engine, sans produire de binaire." width="100%"></a>

<a href="game/main.cpp"><img src="docs/assets/panels/fr/rate.svg" alt="Cadence de la boucle game/main.cpp  ↗ Dans game/main.cpp, target_frequency = 30 fixe un intervalle cible de 33,33 ms entre deux débuts de boucle. Le traitement des événements et l’appel à update() occupent une partie de cet intervalle. Si l’échéance est déjà passée, pacer.wait() revient sans attendre. La cadence réelle peut donc varier." width="100%"></a>

<img src="docs/assets/panels/fr/timing.svg" alt="Exemple à 30 Hz avec 8 ms de travail et 25,33 ms avant la prochaine échéance." width="100%">

<a href="engine/src/engine.cpp"><img src="docs/assets/panels/fr/loop.svg" alt="clock.tick() mesure le temps écoulé. Si process_events(window) signale une fermeture, le moteur détruit la fenêtre puis arrête SDL. Sinon, il appelle update(elapsed_time), puis pacer.wait() avant la mesure suivante." width="100%"></a>

<details>
<summary><img src="docs/assets/panels/fr/steps.svg" alt="Le cycle du moteur Déplier  ↓ Le moteur valide la fréquence avant de démarrer SDL. Il mesure ensuite le temps entre deux appels à clock.tick(). Une demande de fermeture interrompt la boucle avant update() et pacer.wait()." width="100%"></summary>

<img src="docs/assets/panels/fr/lifecycle.svg" alt="Configuration — Dans game/main.cpp, le jeu renseigne les quatre champs de engine::engine_config. Le titre doit pointer vers une chaîne UTF-8 terminée par un caractère nul et valide pendant tout l’appel. La largeur et la hauteur doivent être strictement positives. Le régulateur rejette toute fréquence inférieure à 1 Hz ou trop élevée pour la résolution de l’horloge. Démarrage — Le jeu appelle engine::run sur le fil d’exécution principal et laisse au moteur l’usage exclusif de SDL. Le moteur valide la fréquence avant d’initialiser SDL. Il crée ensuite la fenêtre, vérifie son identifiant et appelle pacer.reset() pour exclure le démarrage de la première période. Mesure du temps — Au début de chaque itération, clock::tick() mesure la durée écoulée depuis l’appel précédent avec std::chrono::steady_clock. La première mesure commence après la création de la fenêtre. Événements — process_events() appelle window::poll_event() jusqu’à ce que la file soit vide (none). Il passe à l’événement suivant si le résultat vaut ignored. Dès qu’une demande de fermeture de la fenêtre ou de l’application est détectée (close_requested), la boucle se termine sans appeler update() ni pacer.wait(). Simulation — update(elapsed_time) reçoit le temps écoulé en secondes. Le type delta_time est un alias de std::chrono::duration&lt;double&gt;. La fonction est encore vide. Régulation — frame_pacer::wait() utilise std::this_thread::sleep_until pour attendre la prochaine échéance sans attente active. Si l’échéance suivante est déjà dépassée, le régulateur repart de l’heure courante pour éviter d’enchaîner les itérations en retard. Arrêt — Le moteur détruit la fenêtre avant d’arrêter SDL. Après une fermeture normale, engine::run renvoie true et main() renvoie EXIT_SUCCESS. En cas d’exception standard, le moteur écrit un diagnostic sur la sortie d’erreur standard et renvoie false. Le jeu se termine alors avec EXIT_FAILURE." width="100%">

</details>

<p align="center"><a href="engine/include/engine/engine.hpp"><img src="docs/assets/panels/fr/config.svg" alt="engine.hpp" width="21%"></a>
<a href="engine/src/core/clock.cpp"><img src="docs/assets/panels/fr/clock.svg" alt="clock.cpp" width="21%"></a>
<a href="engine/src/core/frame_pacer.cpp"><img src="docs/assets/panels/fr/pacer.svg" alt="frame_pacer.cpp" width="21%"></a>
<a href="engine/src/platform/window.cpp"><img src="docs/assets/panels/fr/window.svg" alt="window.cpp" width="21%"></a></p>

<details>
<summary><img src="docs/assets/panels/fr/layout.svg" alt="Arborescence" width="100%"></summary>

<img src="docs/assets/panels/fr/tree.svg" alt="city/ ├── engine/ │   ├── include/engine/         # Interface publique du moteur │   │   └── engine.hpp │   └── src/ │       ├── engine.cpp          # Coordination de l’application │       ├── core/ │       │   ├── clock.hpp │       │   ├── clock.cpp │       │   ├── frame_pacer.hpp │       │   └── frame_pacer.cpp │       └── platform/ │           ├── window.hpp      # Interface interne de la fenêtre │           ├── window.cpp │           └── sdl/ │               ├── sdl_context.hpp │               └── sdl_context.cpp ├── game/ │   └── main.cpp                # Configuration et point d’entrée du jeu ├── docs/ │   ├── guide.fr.md │   ├── guide.en.md │   └── assets/ │       ├── city_banner.png         # Bannière du projet │       ├── panels/                 # Encarts du README │       └── headers/                # Titres et badges du README ├── CMakeLists.txt ├── LICENSE ├── README.md └── README.en.md" width="100%">

</details>

<br>
<a name="memoire"></a>
<img src="docs/assets/headers/memory.svg" alt="03 · Diagnostic mémoire" width="100%">

<img src="docs/assets/panels/fr/asan.svg" alt="AddressSanitizer AddressSanitizer (ASan) vérifie les accès mémoire pendant l’exécution du programme. Il peut signaler une lecture hors limites ou une écriture dans une zone déjà libérée." width="100%">

<img src="docs/assets/panels/fr/diagnostics.svg" alt="Debug · ASan ASan actif par défaut avec Apple Clang, GCC et Clang en mode GNU. Debug · MSVC Le projet active /W4 sans ASan avec MSVC et clang-cl. Release Le projet ne demande pas ASan en Release." width="100%">

En Debug, ces options s’appliquent aux compilateurs compatibles avec les options GCC. CMake mémorise le choix dans `build/debug`.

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

<br>
<a name="contribuer"></a>
<img src="docs/assets/headers/contribute.svg" alt="04 · Contribuer" width="100%">

<img src="docs/assets/panels/fr/rules.svg" alt="Conventions de code Limitez chaque contribution à un objectif et précisez comment vous avez vérifié le changement. Pour une modification de la boucle, indiquez par exemple le profil de compilation et le comportement observé. Si le fonctionnement change, mettez à jour les deux README." width="100%">

<img src="docs/assets/panels/fr/conventions.svg" alt="Nommage — snake_case pour le code, les fichiers et les cibles · Langues — Identifiants en anglais, commentaires en français · C++20 — constexpr, initialiseurs désignés et [[nodiscard]] · RAII — Gestion de la fenêtre native avec std::unique_ptr" width="100%">

<img src="docs/assets/panels/fr/ownership.svg" alt="Configuration et ressources Dans game/main.cpp, constexpr fixe la configuration à la compilation. Chaque champ est nommé explicitement. window et sdl_context interdisent la copie et le déplacement. Le moteur détruit la fenêtre avant d’arrêter SDL, y compris si une exception interrompt la boucle." width="100%">

<img src="docs/assets/panels/fr/signature.svg" alt="Du bitume au code source." width="100%">

<p align="center"><a href="https://github.com/PanDiMou"><img src="docs/assets/panels/fr/author.svg" alt="PanDiMou" width="21%"></a>
<a href="LICENSE"><img src="docs/assets/panels/fr/license.svg" alt="Licence MIT" width="21%"></a>
<a href="docs/guide.fr.md"><img src="docs/assets/panels/fr/guide.svg" alt="Guide texte" width="21%"></a>
<a href="#city"><img src="docs/assets/panels/fr/top.svg" alt="Haut de page ↑" width="21%"></a></p>
