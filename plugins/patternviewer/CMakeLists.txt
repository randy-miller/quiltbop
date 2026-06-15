# Copyright (C) 2023 The Qt Company Ltd.
# SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

qt_add_plugin(patternviewer
    CLASS_NAME PatternViewer
    patternviewer.cpp patternviewer.h
)

target_sources(patternviewer
  PRIVATE
    patterngraphicsview.h
    patterngraphicsview.cpp
)

set_target_properties(patternviewer PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/.."
)

target_link_libraries(patternviewer PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    abstractviewer
)

qt_add_translations(patternviewer
    SOURCE_TARGETS patternviewer
    TS_FILE_BASE patternviewer
)

if(TARGET Qt6::PrintSupport)
    target_link_libraries(patternviewer PRIVATE Qt6::PrintSupport)
endif()
