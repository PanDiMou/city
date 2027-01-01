<p align="right"><strong>FR</strong> · <a href="README.en.md" title="English">EN</a></p>

<img src="assets/city_banner.png" alt="City — Du bitume au code source" width="100%">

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
  © 2027 PanDiMou · City est distribué sous la <a href="LICENSE">licence MIT</a>.
</p>
