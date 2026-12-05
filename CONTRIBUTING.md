# Contributing

First off, thanks for taking a look! 

I am learning C++ while building this project. If you spot mistakes or just know X is better, please tell me.

If you want to contribute, here are a few ground rules:

### 1. Try not to have Magic Numbers for Layout
Please avoid hardcoding magic numbers for widget positions, widths, or heights. We rely on FLTK's layout managers (`Fl_Flex`, `Fl_Grid`) to handle resizing. If a component genuinely needs a fixed threshold (like an animation limit), define it clearly as a constant inside the Impl of it. 

### 2. AI Usage Policy
I use AI to help me with C++ and to bounce ideas off of, but I review every single line and ensure I can explain exactly how and why it works. **Please be able do the same.** 

### How to Submit Changes
If you'd like to add a feature or fix a bug, just fork the repo and open a **Pull Request (PR)**. I'll review it, and if it fits the project, we'll merge it in.
Making issues is also contributing, if you find something please tell me or make an issue, I'd love to know if there are things as early as I can.
