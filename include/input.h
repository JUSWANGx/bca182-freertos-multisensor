#ifndef INPUT_H
#define INPUT_H

enum class DisplayMode {
    TEMPERATURE,
    HUMIDITY,
    LIGHT,
    MOTION
};

DisplayMode nextDisplayMode(DisplayMode mode);
DisplayMode previousDisplayMode(DisplayMode mode);
void inputTask(void* parameters);
void inputInit();

#endif
