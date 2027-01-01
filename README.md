<p align="right"><a href="README.en.md"><img src="docs/assets/headers/switch_en.svg" alt="English" width="122" height="30"></a></p>

<img src="docs/assets/city_banner.png" alt="City — Du bitume au code source" width="100%">

<p align="center">
  <strong>City</strong> est un jeu de construction de villes en développement.<br>
  Son moteur est écrit en <strong>C++20</strong> avec <strong>SDL3</strong>.
</p>

> [!NOTE]
> **État actuel** — City ouvre une fenêtre vide de 1 280 × 720 pixels. La bannière illustre le projet. Pour quitter, fermez la fenêtre.

## Démarrage rapide · Mac avec puce Apple

- **Compilation** — Xcode ou les Command Line Tools, CMake 4.2 ou supérieur et Ninja.
- **Téléchargement** — Git et une connexion Internet pour récupérer City et SDL3.

Dans le terminal, exécutez les commandes suivantes.

```sh
git clone https://github.com/PanDiMou/city.git
cd city
cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/release --target city
./build/release/city
```

---

<p align="center">
  <a href="docs/guide.fr.md">Guide de développement</a> · <a href="LICENSE">Licence MIT</a>
</p>
