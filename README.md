# ⚡ Embedded Whac-A-Mole (Tape-Taupe)

<div align="center">

![C++](https://img.shields.io/badge/Language-C%2B%2B%20%2F%20Arduino-00599C?style=for-the-badge&logo=arduino&logoColor=white)
![Hardware](https://img.shields.io/badge/Hardware-Arduino_Mega_2560-10B981?style=for-the-badge)
![License](https://img.shields.io/badge/License-MIT-F59E0B?style=for-the-badge)

[🇺🇸 English](#-english) · [🇫🇷 Français](#-français)

</div>

---

## 🇺🇸 English

### Overview
A custom-built electronic **Whac-A-Mole (*Tape-Taupe*)** arcade game developed in **C++ on Arduino Mega 2560**, combining embedded firmware engineering and electronic circuit assembly.

- **Context:** University Engineering Project (L2 Computer Science)
- **Co-author:** Built with **Titouan Dufraigne** (Hardware & Software)

### Key Features
- **Real-time arcade responsiveness** — Non-blocking `millis()` timing window with software debouncing.
- **Live I2C LCD telemetry** — Displays score, active prompts, and round feedback in real time.
- **Audio feedback** — Distinct active buzzer tones for hits, misses, and trap warnings.
- **Trap events & progressive difficulty** — 20% trap chance (player must hold back) and shrinking reaction windows as score rises.

### Hardware Specifications

| Component | Details |
| :--- | :--- |
| **Microcontroller** | Arduino Mega 2560 |
| **Inputs** | 6 × Arcade Push Buttons (wired with pull-down resistors) |
| **Visual Outputs** | 6 × Target LEDs + 16×2 I2C LCD (`0x27`) |
| **Audio Output** | Active Buzzer (Pin `7`) |

### Prototype & Gallery

| Circuit Wiring | Final Build | Logic Flow |
| :---: | :---: | :---: |
| ![Circuit](tt/cablage.png) | ![Casing](tt/BoiteFinale.png) | ![Organigram](tt/Organigram.png) |
| *Electronic wiring and pull-down logic* | *Assembled arcade casing* | *Firmware flowchart* |

### Build & Upload
1. Open `GameCode.ino` in the **Arduino IDE**.
2. Install the `LiquidCrystal_I2C` library via the Library Manager.
3. Select **Board → Arduino Mega or Mega 2560** and adjust `PIN_BOUTONS` / `PIN_LEDS` if your wiring differs.
4. Compile and upload.

---

## 🇫🇷 Français

### Présentation
Une borne électronique **Tape-Taupe (Whac-A-Mole)** conçue et programmée en **C++ sur Arduino Mega 2560**, mêlant programmation embarquée et câblage électronique.

- **Contexte :** Projet d'ingénierie universitaire (Licence 2 Informatique)
- **Binôme :** Réalisé avec **Titouan Dufraigne** (Matériel & Logiciel)

### Fonctionnalités Clés
- **Réactivité temps réel** — Fenêtre de réaction non bloquante via `millis()` avec anti-rebond logiciel.
- **Affichage LCD I2C** — Score en direct, consignes de manche et retours visuels.
- **Retour sonore** — Buzzer actif avec tonalités distinctes (succès, échec, alerte piège).
- **Mode piège & difficulté progressive** — 20 % d'événements pièges (ne pas appuyer) et accélération progressive du rythme.

### Compilation & Téléversement
1. Ouvrir `GameCode.ino` dans l'**Arduino IDE**.
2. Installer la bibliothèque `LiquidCrystal_I2C` depuis le gestionnaire de bibliothèques.
3. Sélectionner la carte **Arduino Mega 2560** et vérifier les tableaux `PIN_BOUTONS` / `PIN_LEDS`.
4. Compiler et téléverser.

---

### License
Distributed under the [MIT License](LICENSE).
