QT = core

CONFIG += c++17 cmdline

CONFIG += serial
# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
        Actuators/actuators.cpp \
        Dynamics/dynamics.cpp \
        Libraries/Algebra/LUD.cpp \
        Libraries/Algebra/LookupTable.cpp \
        Libraries/Algebra/MATLAB.cpp \
        Libraries/Algebra/Matrix.cpp \
        Libraries/Algebra/QUATLIB.cpp \
        Libraries/Algebra/Vector.cpp \
        Libraries/Constants/ConstantsValue.cpp \
        Libraries/Constants/Planet.cpp \
        Libraries/Json/Json.cpp \
        Libraries/Plot/qcustomplot.cpp \
        Libraries/Solver/COMMON/PICNTRLR.cpp \
        Libraries/Solver/CSTATE.cpp \
        Libraries/Solver/DMSTATE.cpp \
        Libraries/Solver/DSTATE.cpp \
        Libraries/Solver/DVSTATE.cpp \
        Libraries/Solver/SOLVER.cpp \
        Libraries/Solver/SOLVERS/BGSHP.cpp \
        Libraries/Solver/SOLVERS/EULER.cpp \
        Libraries/Solver/SOLVERS/HEUN.cpp \
        Libraries/Solver/SOLVERS/RK4.cpp \
        Libraries/Solver/SSMODEL.cpp \
        Libraries/Time/DateTime.cpp \
        Libraries/Time/JulianDate.cpp \
        Libraries/Time/SIMTIME.cpp \
        Libraries/Time/Timer.cpp \
        Sensors/sensors.cpp \
        Settings/settings.cpp \
        main.cpp \
        simulator.cpp

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

HEADERS += \
    Actuators/actuators.h \
    Dynamics/dynamics.h \
    Libraries/Algebra/LUD.h \
    Libraries/Algebra/LookupTable.h \
    Libraries/Algebra/MATLAB.h \
    Libraries/Algebra/Matrix.h \
    Libraries/Algebra/QUATLIB.h \
    Libraries/Algebra/Vector.h \
    Libraries/Constants/ConstantsValue.h \
    Libraries/Constants/Planet.h \
    Libraries/Json/Json.h \
    Libraries/Plot/gnuplot.h \
    Libraries/Plot/qcustomplot.h \
    Libraries/Solver/COMMON/PICNTRLR.h \
    Libraries/Solver/CSTATE.h \
    Libraries/Solver/DMSTATE.h \
    Libraries/Solver/DSTATE.h \
    Libraries/Solver/DVSTATE.h \
    Libraries/Solver/IOUTABLE.h \
    Libraries/Solver/SOLVER.h \
    Libraries/Solver/SOLVERS/BGSHP.h \
    Libraries/Solver/SOLVERS/EULER.h \
    Libraries/Solver/SOLVERS/HEUN.h \
    Libraries/Solver/SOLVERS/RK4.h \
    Libraries/Solver/SSMODEL.h \
    Libraries/Time/DateTime.h \
    Libraries/Time/JulianDate.h \
    Libraries/Time/SIMTIME.h \
    Libraries/Time/Timer.h \
    Sensors/sensors.h \
    Settings/settings.h \
    simulator.h
