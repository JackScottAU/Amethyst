/**
 *  Amethyst Operating System - Desktop Widget.
 *  Copyright 2025 Jack Scott <jack@jackscott.id.au>.
 *  Released under the terms of the ISC license.
*/

#include <Graphics/canvas.h>
#include <Graphics/Widget.hpp>
#include <multiboot.h>
#include <Graphics/screenfont.h>

#ifndef INCLUDES_GRAPHICS_DESKTOP_HPP_
#define INCLUDES_GRAPHICS_DESKTOP_HPP_

/**
 * The base widget in the GUI heirachy. Responsible for mouse pointer.
 */
class Desktop : public Widget {
  public:
    Desktop(Canvas* canvas);

    void Redraw();
    void HandleUIEvent(GuiEvent* eventData);

    using Widget::SetPosition;

  private:
    ScreenFont* font;
    Canvas* mouseBacking;
    const char* text;
    sint16 mouseX; // you would think this would need to be unsigned, but it's easier if it's signed because we can do the wraparound checks easier.
    sint16 mouseY;
    void DrawMouse();

    /// @brief Copies the mouse backing buffer to where the mouse currently is (removes the mouse pointer - step 1).
    void CopyMouseBufferToCanvas();

    /// @brief Copies the main canvas where the mouse is to the mouse backing buffer (step 2, after mouse position changes).
    void CopyCanvasToMouseBuffer();
};

#endif  // INCLUDES_GRAPHICS_DESKTOP_HPP_
