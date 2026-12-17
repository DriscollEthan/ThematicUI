# Installation and Setup Guide
### Minimum Unreal Engine Verision: 5.4.0

### Projects Folder
1. Download the ZIP file Thematic Ui from Github
2. Unzip Thematic Ui
3. In your Unreal Project Folder containing the .uproject file, go to the **Plugins** folder.
4. Put the Thematic Ui Plugin in this Plugins Folder. Ensure that structure goes: **Plugins/Thematic Ui/(Thematic Ui Plugin Files)**

### Engine Folder
1. Download the ZIP file Thematic Ui from Github
2. Unzip Thematic Ui
3. In your Unreal Engine Install Folder, find and go to the Plugins Folder under **Engine/Plugins**
4. Put the Thematic Ui Plugin in this Plugins Folder. Ensure that structure goes: **Plugins/Thematic Ui/(Thematic Ui Plugin Files)**

# Unreal Setup
1. Once in your Unreal Project, under the **Edit** tab, click on **Plugins**.
2. In the Plugins section search for **Thematic Ui** and ensure that the check box is checked, so that Thematic Ui is turned on. *You may have to restart your editor.*
- *Enabling Thematic Ui will enable both the Thematic Ui Plugin and Common UI plugin. Common UI is required for Thematic Ui, since Thematic Ui ties directly into Common UI for User Input and Navigation.* 
![Both CommonUI and ThematicUi Enabled](./ImageRefs/ThematicUiAndCommonUiEnabled.png)

### Common UI Setup
1. Well in the Unreal Project, under the **Edit** open up the **Project Settings**
2. Scroll down to the **Engine Tab** and open up **General Settings**
3. Look for the **Default Classes** tab and find **Game Viewport Client Class** then change the class to **CommonGameViewportClient**
![CommonUI Game Viewport Client Class Location](./ImageRefs/CommonUiGameViewportClient.png)
4. Scroll up to the  **Game Tab** and open up **Common Input Settings**
5. Look for the **Input** tab and turn on **Enable Enhanced Input Support**
![CommonUI Enable Enhanced Input Support](./ImageRefs/CommonUiEnhancedInputEnabled.png)

### Thematic Ui Setup
1. Well in the Unreal Project, under the **Edit** open up the **Project Settings**
2. Scroll down to the **Plugins Tab** and open up **Thematic Ui Settings**
3. In the **Default Input** tab ensure that the **Default Input Mapping Context** and **Default Click Input Action** are set to valid objects. The default objects should be in the plugin content folder if needed.
4. If the settings are showing up as invalid, you may need to import the default settings from the plugin's config folder. 
![Thematic Ui Import Default Config File](./ImageRefs/ThematicUiImportConfigDefaults.png)

5. Set Theme defaults for Thematic Ui Widgets to inherit from when being created, or using default values.
![Thematic Ui Settings](./ImageRefs/ThematicUiSettings.png)