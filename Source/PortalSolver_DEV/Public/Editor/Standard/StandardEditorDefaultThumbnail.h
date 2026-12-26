#pragma once

#define STANDARD_EDITOR_DEFAULT_THUMBNAIL_WIDTH  1024
#define STANDARD_EDITOR_DEFAULT_THUMBNAIL_HEIGHT 1024

#ifdef __JETBRAINS_IDE__
static constexpr uint8 StandardEditorDefaultThumbnailData[] = {};
#else
#include "Editor/Standard/StandardEditorDefaultThumbnailData.h"
#endif
