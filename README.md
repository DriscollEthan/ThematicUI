<!-- 
  README TEMPLATE
  Copy this file, rename to README.md, and replace all {PLACEHOLDERS}.
  Based on: https://github.com/maximosovsky/readme-guidelines
-->

<div align="center">

# **Thematic Ui** <img src="./Resources/Icon128.png" width="32">

![Unreal Engine](https://img.shields.io/badge/Unreal_Engine-5.4+-0E1128?style=for-the-badge&logo=unrealengine&logoColor=white)
![License](https://img.shields.io/badge/License-MIT-0e1128?style=for-the-badge)

**Themes for UI Creation in Unreal**

</div>

> I got tired of always recreating the same controller supported widgets, and going through every menu to update the style to the update art style. So I created Thematic Ui to provide full controller supported widgets, and an easy object based Theme system to quickly update every widget.

<div align="center">
  <img src="./Resources/Icon128.png" width="32" alt="{Thematic Ui} preview">
  <br><br>
  <a href="./Docs/Thematic%20Ui%20Standard.md">Thematic Ui Standard Doc</a>
  <br><br>
  <a href="#-quick-start">Quick Start</a> · <a href="#-features">Features</a> · <a href="#-tech-stack">Tech Stack</a> · <a href="#-roadmap">Roadmap</a>
</div>

---

## 💡 Concept

The entire goal of Thematic Ui was to create a preset of widgets that have full controller support, and have an easy way to set the style for many widgets in different menus, once. For controller support, Thematic Ui uses Common UI to provide for a full suite of controller support. For theming, Thematic Ui is inspired by Godot's theme object system, where I create the theme once, apply it to each widget, and then can change it at anytime and have it apply with every widget. Using these two pillars of controller support, and themes, Thematic Ui is designed to be used by UI Designers to quickly create and desing menus in Unreal.

---

## ✨ Features

| Feature | Description |
|---------|-------------|
| 🚀 Rapid Iteration | Preset widgets, and easy to change Theme Objects, allow for quick creation of UI screens, with great creative freedom. |
| 🎮 Responsive | Full controller support alongside full keyboard and mouse support. |
| 🌊 Dynamic | Quickly changes the look between different interaction states, with the ability to change the look of each state live. |
| ⚙️ Streamlined Process | Provide controls for what is needed to control the widget, and removed unnecessary options that are never used. |

---

## 🚀 Quick Start

[Link to Setup Guide](./Docs/Thematic%20Ui%20Setup%20Guide.md)

---

## 🏗️ Tech Stack

| Layer | Technology |
|-------|-----------|
| Frontend | {React / Vue / etc.} |
| Backend | {Node.js / Python / etc.} |
| Database | {PostgreSQL / MongoDB / etc.} |
| Styling | {TailwindCSS / CSS / etc.} |

<details>
<summary>📁 Project Structure</summary>

```
ThematicUi/
├── Config/
|    └── DefaultGame.ini            #Project Setting Defaults
├── Content/
|    ├── InputData                  #Default Input Data
|    ├── Resources                  #Default Resource Image
|    └── Themes                     #Default Theme Data
├── Source/
|   └──ThematicUI/
|       ├── Public/
|       |   ├── ThematicData/
│       |   ├── ThematicModule/
│       |   └── ThematicWidgets/
|       └── Private/
|           ├── ThematicData/
│           ├── ThematicModule/
│           └── ThematicWidgets/
├── README.md
└── ThematicUI.uplugin
```

</details>

---

## 🗺️ Roadmap

- [x] {Completed feature}
- [x] {Completed feature}
- [ ] {Planned feature}
- [ ] {Planned feature}
- [ ] {Planned feature}

---

## 🤝 Contributing

Fork → `feature/name` → PR

{Optional: link to CONTRIBUTING.md or Code of Conduct}

---

## 📄 License

[{Author Name}](https://www.linkedin.com/in/{profile}/). Licensed under [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/).
