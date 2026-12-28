#include "ui.h"
#include "building.h"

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
    
    if (active_tool == BUILD) {
        const char *ui_tile = "NONE";
        switch (active_tile) {
            case TILE_FLOOR:
                ui_tile = "floor";
                break;
            case TILE_WALL:
                ui_tile = "wall";
                break;
            case TILE_EMPTY:
                ui_tile = "empty";
                break;
            case TILE_DOOR:
                ui_tile = "door";
                break;
            default:
                ui_tile = "none";
        }
        DrawText(ui_tile,4,12,7,GREEN);
    }
}
