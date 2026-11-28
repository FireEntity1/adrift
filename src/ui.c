#include "ui.h"

void update_ui(Tools active_tool) {

    const char *ui_tool = "NONE";
        switch (active_tool) {
            case BUILD:
                ui_tool = "BUILD";
                break;
            default:
                break;
            
        };
        DrawText(ui_tool,4,4,10,GREEN);
}
