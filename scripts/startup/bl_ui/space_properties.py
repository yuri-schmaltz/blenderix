# SPDX-FileCopyrightText: 2009-2023 Blender Authors
#
# SPDX-License-Identifier: GPL-2.0-or-later

from bpy.types import Panel


class PROPERTIES_PT_navigation_bar(Panel):
    bl_space_type = 'PROPERTIES'
    bl_region_type = 'NAVIGATION_BAR'
    bl_label = "Navigation Bar"
    bl_options = {'HIDE_HEADER'}

    def draw(self, context):
        layout = self.layout

        view = context.space_data

        # The navigation bar is a horizontal strip above the panels, so the tabs
        # have to be laid out in a row to stay on one line and remain readable.
        row = layout.row()
        if view.search_filter:
            row.prop_tabs_enum(
                view, "context", data_highlight=view,
                property_highlight="tab_search_results",
            )
        else:
            row.prop_tabs_enum(view, "context")


class PROPERTIES_PT_selection_required(Panel):
    bl_space_type = 'PROPERTIES'
    bl_region_type = 'WINDOW'
    bl_context = 'selection_required'
    bl_label = "Selection Required"
    bl_options = {'HIDE_HEADER'}

    def draw(self, _context):
        self.layout.label(text="Select a mesh to view its properties", icon='INFO')


classes = (
    PROPERTIES_PT_navigation_bar,
    PROPERTIES_PT_selection_required,
)

if __name__ == "__main__":  # only for live edit.
    from bpy.utils import register_class
    for cls in classes:
        register_class(cls)
