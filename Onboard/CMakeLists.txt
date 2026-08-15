cmake_minimum_required(VERSION 3.16)

project(Onboard LANGUAGES C)

add_executable(Onboard main.c
    Auxilaries/ConstantsAndMathematics.c Auxilaries/ConstantsAndMathematics.h Auxilaries/DateAndTime.c
    Auxilaries/DateAndTime.h Auxilaries/Matrix.c Auxilaries/Matrix.h Auxilaries/serialport.c
    Auxilaries/serialport.h Auxilaries/Vector.c Auxilaries/Vector.h
    Control/control.h Control/control.c
    Guidance/guidance.h Guidance/guidance.c
    Navigation/navigation.h Navigation/navigation.c
    Estimation/estimation.h Estimation/estimation.c
    DataManager/datamanager.h DataManager/datamanager.c)

include(GNUInstallDirs)
install(TARGETS Onboard
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
