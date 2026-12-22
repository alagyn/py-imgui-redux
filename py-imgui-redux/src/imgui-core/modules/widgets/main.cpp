#include "imgui.h"
#include <bind-imgui/imgui-modules.h>
#include <binder/wraps.h>

#include <imgui_internal.h>

#include <bind-imgui/texture.h>

void init_widgets_main(py::module& m)
{
    m.def(
        IMFUNC(Button),
        "label"_a,
        py::arg_v("size", ImVec2(0, 0), "Vec2(0, 0)")
    );
    m.def(IMFUNC(SmallButton), "label"_a);
    m.def(IMFUNC(InvisibleButton), "str_id"_a, "size"_a, "flags"_a = 0);
    m.def(
        "ArrowButton",
        [](const char* str_id, int dir)
        {
            return ImGui::ArrowButton(str_id, static_cast<ImGuiDir>(dir));
        },
        "str_id"_a,
        "dir"_a
    );
    m.def(
        "CheckBox",
        [](const char* label, BoolRef cur_state)
        {
            return ImGui::Checkbox(label, &cur_state->val);
        },
        "label"_a,
        "cur_state"_a
    );
    m.def(
        "CheckBoxFlags",
        [](const char* label, IntRef cur_flags, int flags_value)
        {
            return ImGui::CheckboxFlags(label, &cur_flags->val, flags_value);
        },
        "label"_a,
        "cur_flags"_a,
        "flags_value"_a
    );
    m.def(
        "RadioButton",
        py::overload_cast<const char*, bool>(ImGui::RadioButton),
        "label"_a,
        "value"_a,
        "Create a radio button, returns true if pressed"
    );
    m.def(
        "RadioButton",
        [](const char* label, IntRef v, int v_button)
        {
            return ImGui::RadioButton(label, &v->val, v_button);
        },
        "label"_a,
        "v"_a,
        "v_button"_a,
        R"<>(
            Shorthand for

            .. code-block:: python

                curButton = 0
                if imgui.RadioButton("label", curButton == 1):
                    curButton = 1)<>"
    );
    m.def(
        IMFUNC(ProgressBar),
        "fraction"_a,
        py::arg_v("size_arg", ImVec2(-FLT_MIN, 0), "Vec2(-FLT_MIN, 0)"),
        "overlay"_a = nullptr
    );
    QUICK(Bullet);

    m.def(IMFUNC(TextLink), "label"_a);
    m.def(IMFUNC(TextLinkOpenURL), "label"_a, "url"_a);

    // Images
    m.def(
        "Image",
        [](const Texture& tex,
           const ImVec2& size,
           const ImVec2& uv0,
           const ImVec2& uv1)
        {
            ImGui::Image(ImTextureRef(tex.texID), size, uv0, uv1);
        },
        "texID"_a,
        "size"_a,
        py::arg_v("uv0", ImVec2(0, 0), "Vec2(0, 0)"),
        py::arg_v("uv1", ImVec2(1, 1), "Vec2(1, 1)")
    );

    m.def(
        "ImageWithBg",
        [](const Texture& tex,
           const ImVec2& image_size,
           const ImVec2& uv0,
           const ImVec2& uv1,
           const ImVec4& bg_col,
           const ImVec4& tint_col)
        {
            ImGui::ImageWithBg(
                ImTextureRef(tex.texID),
                image_size,
                uv0,
                uv1,
                bg_col,
                tint_col
            );
        },
        "texID"_a,
        "image_size"_a,
        py::arg_v("uv0", ImVec2(0, 0), "Vec2(0, 0)"),
        py::arg_v("uv1", ImVec2(1, 1), "Vec2(1, 1)"),
        py::arg_v("bg_col", ImVec4(0, 0, 0, 0), "Vec4(0, 0, 0, 0)"),
        py::arg_v("tint_col", ImVec4(1, 1, 1, 1), "Vec4(1, 1, 1, 1)")
    );

    m.def(
        "ImageButton",
        [](const char* str_id,
           Texture tex,
           ImVec2 size,
           ImVec2 uv0,
           ImVec2 uv1,
           ImVec4 bg_col,
           ImVec4 tint_col)
        {
            return ImGui::ImageButton(
                str_id,
                ImTextureRef(tex.texID),
                size,
                uv0,
                uv1,
                bg_col,
                tint_col
            );
        },
        "str_id"_a,
        "texID"_a,
        "size"_a,
        py::arg_v("uv0", ImVec2(0, 0), "Vec2(0, 0)"),
        py::arg_v("uv1", ImVec2(1, 1), "Vec2(1, 1)"),
        py::arg_v("bg_col", ImVec4(0, 0, 0, 0), "Vec4(0, 0, 0, 0)"),
        py::arg_v("tint_col", ImVec4(1, 1, 1, 1), "Vec4(1, 1, 1, 1)")
    );

    // Combo
    m.def(IMFUNC(BeginCombo), "label"_a, "preview_value"_a, "flags"_a = 0);
    QUICK(EndCombo);

    // Use Selectable instead

    // Listbox
    m.def(
        IMFUNC(BeginListBox),
        "label"_a,
        py::arg_v("size", ImVec2(0, 0), "Vec2(0, 0)")
    );
    QUICK(EndListBox);
    // Ignoreing old ListBox() funcs
    // Use Selectable instead

    //Selectable
    m.def(
        "Selectable",
        py::overload_cast<const char*, bool, int, const ImVec2&>(
            ImGui::Selectable
        ),
        "label"_a,
        "selected"_a = false,
        "flags"_a = 0,
        py::arg_v("size", ImVec2(0, 0), "Vec2(0, 0)")
    );

    // Ignoring core ImGUI plotting in favor of ImPlot
    // Ignoring Value() funcs in favor of python string formatting

    // Menus
    QUICK(BeginMenuBar);
    QUICK(EndMenuBar);
    QUICK(BeginMainMenuBar);
    QUICK(EndMainMenuBar);
    m.def(IMFUNC(BeginMenu), "label"_a, "enabled"_a = true);
    QUICK(EndMenu);
    m.def(
        "MenuItem",
        py::overload_cast<const char*, const char*, bool, bool>(ImGui::MenuItem),
        "label"_a,
        "shortcut"_a = nullptr,
        "selected"_a = false,
        "enabled"_a = true
    );
    m.def(
        "MenuItem",
        [](const char* label,
           const char* shortcut,
           BoolRef p_selected,
           bool enabled)
        {
            return ImGui::MenuItem(label, shortcut, &p_selected->val, enabled);
        },
        "label"_a,
        "shortcut"_a, // no default for this one
        "selected"_a = nullptr,
        "enabled"_a = true
    );

    // Tooltips
    QUICK(BeginTooltip);
    QUICK(EndTooltip);
    m.def(
        "SetTooltip",
        [](const char* value)
        {
            ImGui::SetTooltip(value);
        },
        "value"_a
    );

    QUICK(BeginItemTooltip);
    m.def(
        "SetItemTooltip",
        [](const char* value)
        {
            ImGui::SetItemTooltip(value);
        },
        "value"_a
    );

    // Popups
    m.def(IMFUNC(BeginPopup), "str_id"_a, "flags"_a = 0);
    m.def(
        "BeginPopupModal",
        [](const char* name, BoolRef p_open, int flags)
        {
            bool* xxx = nullptr;
            if(p_open)
            {
                xxx = &(p_open->val);
            }

            return ImGui::BeginPopupModal(name, xxx, flags);
        },
        "name"_a,
        "p_open"_a = nullptr,
        "flags"_a = 0
    );
    QUICK(EndPopup);

    m.def(
        "OpenPopup",
        py::overload_cast<const char*, int>(ImGui::OpenPopup),
        "str_id"_a,
        "popup_flags"_a = 0
    );
    m.def(
        "OpenPopup",
        py::overload_cast<ImGuiID, int>(ImGui::OpenPopup),
        "id"_a,
        "popup_flags"_a = 0
    );
    m.def(IMFUNC(OpenPopupOnItemClick), "str_id"_a = nullptr, "popup_flags"_a = 0);
    QUICK(CloseCurrentPopup);

    m.def(
        IMFUNC(BeginPopupContextItem),
        "str_id"_a = nullptr,
        "popup_flags"_a = 0
    );
    m.def(
        IMFUNC(BeginPopupContextWindow),
        "str_id"_a = nullptr,
        "popup_flags"_a = 0
    );
    m.def(
        IMFUNC(BeginPopupContextVoid),
        "str_id"_a = nullptr,
        "popup_flags"_a = 0
    );
    m.def(
        "IsPopupOpen",
        py::overload_cast<const char*, int>(ImGui::IsPopupOpen),
        "str_id"_a,
        "flags"_a = 0
    );

    // Logging
    m.def(IMFUNC(LogToTTY), "auto_open_depth"_a = -1);
    m.def(IMFUNC(LogToFile), "auto_open_depth"_a = -1, "filename"_a = nullptr);
    m.def(IMFUNC(LogToClipboard), "auto_open_depth"_a = -1);
    QUICK(LogFinish);
    QUICK(LogButtons);
    m.def(
        "LogText",
        [](const char* text)
        {
            ImGui::LogText(text);
        },
        "text"_a
    );

    // Drag and Drop
    m.def(IMFUNC(BeginDragDropSource), "flags"_a = 0);
    m.def(IMFUNC(SetDragDropPayload), "type"_a, "data"_a, "size"_a, "cond"_a = 0);
    QUICK(EndDragDropSource);
    QUICK(BeginDragDropTarget);
    m.def(IMFUNC(AcceptDragDropPayload), "type"_a, "flags"_a = 0);
    QUICK(EndDragDropTarget);
    QUICK(GetDragDropPayload);

    // Disabling
    m.def(IMFUNC(BeginDisabled), "disabled"_a = true);
    QUICK(EndDisabled);

    // Clipping
    m.def(
        IMFUNC(PushClipRect),
        "clip_rect_min"_a,
        "clip_rect_max"_a,
        "intersect_with_current_clip_rect"_a
    );
    QUICK(PopClipRect);

    // Focus
    QUICK(SetItemDefaultFocus);
    m.def(IMFUNC(SetKeyboardFocusHere), "offset"_a = 0);
    QUICK(SetNextItemAllowOverlap);

    // Widget Queries
    m.def(IMFUNC(IsItemHovered), "flags"_a = 0);
    QUICK(IsItemActive);
    QUICK(IsItemFocused);
    m.def(IMFUNC(IsItemClicked), "mouse_button"_a = 0);
    QUICK(IsItemVisible);
    QUICK(IsItemEdited);
    QUICK(IsItemActivated);
    QUICK(IsItemDeactivated);
    QUICK(IsItemDeactivatedAfterEdit);
    QUICK(IsItemToggledOpen);
    QUICK(IsAnyItemHovered);
    QUICK(IsAnyItemActive);
    QUICK(IsAnyItemFocused);
    QUICK(IsItemDisabled);
    QUICK(GetItemID);
    QUICK(GetItemRectMin);
    QUICK(GetItemRectMax);
    QUICK(GetItemRectSize);
    QUICK(GetItemFlags);

    m.def(
        IMFUNC(GetItemClickedCountWithSingleClickDelay),
        "mouse_button"_a = 0,
        "delay"_a = -1.0f
    );

    // Viewports
    QUICK(GetMainViewport);

    // Drawlists
    m.def(
        "GetBackgroundDrawList",
        static_cast<ImDrawList* (*)(void)>(ImGui::GetBackgroundDrawList),
        py::return_value_policy::reference
    );
    m.def(
        "GetForegroundDrawList",
        static_cast<ImDrawList* (*)(void)>(ImGui::GetForegroundDrawList),
        py::return_value_policy::reference
    );

    // Misc Utilities
    m.def(
        "IsRectVisible",
        py::overload_cast<const ImVec2&>(ImGui::IsRectVisible),
        "size"_a
    );
    m.def(
        "IsRectVisible",
        py::overload_cast<const ImVec2&, const ImVec2&>(ImGui::IsRectVisible),
        "rect_min"_a,
        "rect_max"_a
    );
    QUICK(GetTime);
    QUICK(GetFrameCount);
    QUICK(GetDrawListSharedData);
    m.def(IMFUNC(GetStyleColorName), "idx"_a);
    m.def(IMFUNC(SetStateStorage), "storage"_a);
    QUICK(GetStateStorage);

    // Input Utilities
    // These need overload casts because imgui_internal has overloads
    m.def("IsKeyDown", py::overload_cast<ImGuiKey>(ImGui::IsKeyDown), "key"_a);
    m.def(
        "IsKeyPressed",
        py::overload_cast<ImGuiKey, bool>(ImGui::IsKeyPressed),
        "key"_a,
        "repeat"_a = true
    );
    m.def(
        "IsKeyReleased",
        py::overload_cast<ImGuiKey>(ImGui::IsKeyReleased),
        "key"_a
    );
    m.def(
        "IsKeyChordPressed",
        py::overload_cast<ImGuiKeyChord>(ImGui::IsKeyChordPressed),
        "key_chord"_a
    );
    m.def(IMFUNC(GetKeyPressedAmount), "key"_a, "repeat_delay"_a, "rate"_a);
    m.def(IMFUNC(GetKeyName), "key"_a);
    m.def(IMFUNC(SetNextFrameWantCaptureKeyboard), "want_capture_keyboard"_a);

    // Shortcut utilities
    m.def(
        "Shortcut",
        py::overload_cast<ImGuiKeyChord, ImGuiInputFlags>(ImGui::Shortcut),
        "key_chord"_a,
        "flags"_a = 0
    );
    m.def(IMFUNC(SetNextItemShortcut), "key_chord"_a, "flags"_a = 0);
    m.def(
        "SetItemKeyOwner",
        py::overload_cast<ImGuiKey>(ImGui::SetItemKeyOwner),
        "key"_a
    );

    // Mouse Input Utilities
    m.def(
        "IsMouseDown",
        py::overload_cast<ImGuiMouseButton>(ImGui::IsMouseDown),
        "button"_a
    );
    m.def(
        "IsMouseClicked",
        py::overload_cast<ImGuiMouseButton, bool>(ImGui::IsMouseClicked),
        "button"_a,
        "repeat"_a
    );
    m.def(
        "IsMouseReleased",
        py::overload_cast<ImGuiMouseButton>(ImGui::IsMouseReleased),
        "button"_a
    );
    //m.def(IMFUNC(IsMouseDoubleClicked), "button"_a);
    m.def(
        "IsMouseDoubleClicked",
        py::overload_cast<ImGuiMouseButton>(ImGui::IsMouseDoubleClicked),
        "button"_a
    );
    m.def(
        "IsMouseReleasedWithDelay",
        py::overload_cast<ImGuiMouseButton, float>(
            ImGui::IsMouseReleasedWithDelay
        ),
        "button"_a,
        "delay"_a
    );

    m.def(IMFUNC(IsMouseHoveringRect), "r_min"_a, "r_max"_a, "clip"_a = true);
    m.def(IMFUNC(IsMousePosValid), "mouse_pos"_a = nullptr);
    // Ignoreing IsAnyMouseDown()
    QUICK(GetMousePos);
    QUICK(GetMousePosOnOpeningCurrentPopup);
    m.def(IMFUNC(IsMouseDragging), "button"_a, "lock_threshold"_a = -1.0f);
    m.def(IMFUNC(GetMouseDragDelta), "button"_a = 0, "locl_threshold"_a = -1.0f);
    m.def(IMFUNC(ResetMouseDragDelta), "button"_a = 0);
    QUICK(GetMouseCursor);
    m.def(IMFUNC(SetMouseCursor), "cursor_type"_a);
    m.def(IMFUNC(SetNextFrameWantCaptureMouse), "want_capture_mouse"_a);

    // Clipboard utilities
    QUICK(GetClipboardText);
    m.def(IMFUNC(SetClipboardText), "text"_a);

    // Settings/.ini utilities
    m.def(IMFUNC(LoadIniSettingsFromDisk), "filename"_a);
    m.def(
        "LoadIniSettingsFromMemory",
        [](const char* data)
        {
            ImGui::LoadIniSettingsFromMemory(data);
        },
        "data"_a
    );
    m.def(IMFUNC(SaveIniSettingsToDisk), "filename"_a);
    m.def(
        "SaveIniSettingsToMemory",
        []()
        {
            return ImGui::SaveIniSettingsToMemory();
        },
        py::return_value_policy::reference
    );

    // Debug Utilities
    m.def(IMFUNC(DebugTextEncoding), "text"_a);
    m.def(IMFUNC(DebugFlashStyleColor), "idx"_a);
    QUICK(DebugStartItemPicker);

    // Ignoring allocator functions
}
