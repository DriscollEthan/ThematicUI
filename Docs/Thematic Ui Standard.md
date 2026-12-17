# Thematic Ui Standard Documentation
- **Minimum Unreal Verision: 5.4**

## What Is Thematic Ui?
Thematic Ui is a plugin in Unreal Engine 5 that essentially runs a theming engine over pre created widgets. Thematic Ui ties into Common UI's Input system to have a modern approach to Input. Thematic Ui Widget's also self sufficently provide full controller support, with the help of Common Ui without the additional need of extra code to setup.

## Creating a Widget
Thematic Ui Widgets are all a type of **CommonUserWidget** that inherit from **ThematicUiWidget**.
1. Create a new Common User Widget to be the base widget of your screen.
![Thematic Ui How To Create Main Widget](./ImageRefs/ThematicUiCreateMainWidget.png)

2. In the Thematic Ui Category, choose which wiget you want and drag it into the widget overview.

![Thematic Ui Palette Overview](./ImageRefs/ThematicUiPalette.png)

3. To change the Widget Theme, click on the widget and go the details panel. Scroll down the section called **Thematic Ui**
4. Open up the section called: **Primary Widget Data** to change anything about the style and general look of the widget, including **Is Disabled**

![Thematic Ui Details Section](./ImageRefs/ThematicUiDetailsSection.png)

## What is a Theme?
Themes in Thematic Ui are a Data Asset that can be inherited by other Themes to provide a given set of widget style data that are easily applied to Thematic UI Widgets. Themes have 4 different states that they can be in they are: Default, Hovered, Pressed, and Disabled. Each state includes: image data, slider fill color, text color, text font data, font size override data, and a sound asset.
![Thematic Ui Theme Data Asset Example](./ImageRefs/ThematicUiThemeDataAsset.png)

### How to Create a Theme:
1. Right Click on the Content Browser.
2. Hover on **Miscellanous**
3. Click on Data Asset

![Thematic Ui Where To Find Data Asset](./ImageRefs/ThematicUiWhereToFindDataAssets.png)

4. Create a type of **Thematic Ui Theme Data Asset**

![Thematic Ui Where To Find Theme Data Asset In List](./ImageRefs/ThematicUiWhereToFindThemeDataAsset.png)

## What is Theme Overiding?
Theme overriding is a way to change how a specific piece of a Theme Style can look compared to the Original Theme Data in the Theme Data Asset.

![Thematic Ui Theme Override Section before Override](./ImageRefs/ThematicUiNoThemeOverriden.png)

### How to Override a Theme
1. Scroll down to the **Thematic Ui Tab**
2. Open up the **Primary Widget Data Tab**
3. Open up which **Theme State** you want to override.
4. Click on on the checkbox next to each section you want to override.
5. Change the data in that section you want to override

![Thematic Ui Theme Override Section After Override](./ImageRefs/ThematicUiThemeOverriden.png)

## How Does Theme Calculation Work?
### Widget Process
1. Thematic Ui Widget will check for a Theme Data Asset, and grab the Theme Data.
2. If the Theme Data Asset has a Parent Data Asset, then it will go up the hierarchy to get the Theme Data from it's Parent(s) and then go through the converision process and return Base Theme Data with no override specifiers. If the Theme Data Asset doesn't have a parent it will just hand over it's Theme Data.
3. The Widget will get the Base Theme Data by converting it's Override Theme Data into Base Theme Data via the Data Converision Process. If there is no Theme Data Asset, it will just directly convert its Override Theme Data into Base Theme Data
4. The Widget set's an internal ThemeData Variable which is then used by widgets to determine how they should look, and what sounds they should use.

### Data Converision Process
- Context: **FThematicUiTheme is the structure that holds the styling details.** || **FThematicUiThemeData is the structure that holds one FThematicUiTheme for every state, (Default, Hovered, etc.).**
- Context: FThematicUiThemeDataOverride Converts FThematicUiThemeOverride into FThematicUiTheme and this is done for each state. This function is called: **ConvertToTheme**
- Context: FThematicUiThemeOverride holds both the same style data as FThematicUiTheme and a boolean variable for each style variable, that signifies if that style variable is overwritten or not.
1. ConvertToTheme creates a FThematicUiTheme as a local variable 
2. Then it goes through each style variable and either grab's the override's style variable if it's boolean toggle is set to true. Otherwise it grabs the Theme's style variable.

## Common UI Virtual Mouse Support for Sliders
- Context: For controller support with Common UI it treats the controller selecting different widgets as a virtual mouse cursor. So when you focus a slider and try to use slate to change the values, it actually just goes to the next widget in that direction.
- Context: My solution to this is to override the navigation defaults for moving Right and Left with a custom function that returns the slider widget and increments/decrements the current value accordingly when you select the widget to change the slider value.
1. When you select the slider, the slider's older navigation data is stored and saved in a variable.
2. The slider's navigation for right and left is set to a custom function that increments/decrements the slider's current value, and then returns the current slider to be **focused**.
3. When you deselect the slider using the same input, it will set reset navigation data back to the old stored navigation data from before the slider selection.

## Disabled
1. Toggles internal boolean for IsDisabled which is used to lock out TuiHasUserFocus from ever being true, and used to check for interactions and skip any interaction inputs, and functionality.
2. Set Theme Disabled and ensure the Thematic Ui Widget uses the Disabled style guide even when the widget thinks it should set the theme otherwise, the theme always gets set to Disabled.
- Note: When a widget is disabled it can still have **UserFocus** meaning a user is focusing the widget. But it can never be interacted with.
- This is done for 2 reasons: 1. Slate Widget **IsEnabled** when turned off can still override the style and show a transulcent color on the widget. 2. Sometimes disabling widgets focus event can break navigation if you rely on the disabled widget to reach the enabled widget.

<!-- # Design Layouts - I guess just where the data is?? Fuck this piece maybe?
# Interactions - Common UI / Base Slate? -->

## Licensing
Copyright 2025-2026 Ethan Driscoll

MIT License:

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the “Software”), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
