# Thematic Ui Standard Documentation
## What Is Thematic Ui?
Thematic Ui is a plugin in Unreal Engine 5 that essentially runs a theming engine over pre created widgets. Thematic Ui ties into Common UI's Input system to have a modern approach to Input. Thematic Ui Widget's also self sufficently provide full controller support, with the help of Common Ui without the additional need of extra code to setup.

## What is a Theme?
Themes in Thematic Ui are a Data Asset that can be inherited by other Themes to provide a given set of widget style data that are easily applied to Thematic UI Widgets. Thmes have 4 different states that they can be in they are: Default, Hovered, Pressed, and Disabled. Each state includes: image data, slider fill color, text color, text font data, font size override data, and a sound asset.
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

## Slider Funny Navigation Takeover with Common UI - Just Describe it


## Disabled - Needs Fixing and Description


<!-- # Design Layouts - I guess just where the data is?? Fuck this piece maybe?
# Interactions - Common UI / Base Slate? -->