QT += gui

TEMPLATE = lib
DEFINES += EATRIVIAL_LIBRARY

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0
DEFINES += _USE_MATH_DEFINES ADD_ HAVE_LAPACK_CONFIG_H LAPACK_COMPLEX_STRUCTURE TINYXML2_EXPORT RLOTTIE_BUILD
# 定义使用共享库
DEFINES += SLVS_LIB_SHARED

# 根据构建类型链接对应的库文件
CONFIG(debug, debug|release) {
    # Debug模式
    LIBS += -L$$PWD/../SolveSpaceLib/build/libslvs/Debug -llibslvs
    # 将DLL复制到输出目录
    # QMAKE_POST_LINK += $$quote($$QMAKE_COPY $$shell_path($$PWD/../SolveSpaceLib/build/Debug/libslvs.dll) $$shell_path($$OUT_PWD/debug/)$$escape_expand(\n\t))
} else {
    # Release模式
    LIBS += -L$$PWD/../SolveSpaceLib/build/libslvs/Release -llibslvs
    # 将DLL复制到输出目录
    # QMAKE_POST_LINK += $$quote($$QMAKE_COPY $$shell_path($$PWD/../SolveSpaceLib/build/Release/libslvs.dll) $$shell_path($$OUT_PWD/release/)$$escape_expand(\n\t))
}

QMAKE_CXXFLAGS += /utf-8

#INCLUDEPATH +="C:\msys64\mingw32\include\eigen3"
INCLUDEPATH += $$PWD/../eigen3
INCLUDEPATH += $$PWD/../SolveSpaceLib/libslvs/include
INCLUDEPATH +="c:\Qt\5.15.2\msvc2019_64\include"
INCLUDEPATH +="c:\Qt\5.15.2\msvc2019_64\include\freetype"
INCLUDEPATH +=$$PWD/include
# LIBS += -L$$PWD/lib -llibblas -lliblapack -lliblapacke
LIBS += -L$$PWD/lib -lopenblas -llapack
# LIBS += -L"D:\msys64\mingw32\lib" -llapack
LIBS += -lfreetype

SOURCES += \
    _constants.cpp \
    _graphiclibqt.cpp \
    algorithm/_path.cpp \
    algorithm/_ratefunc.cpp \
    animation/_anim.cpp \
    animation/_changeclranim.cpp \
    animation/_dashanim.cpp \
    animation/_fadeout.cpp \
    animation/_movalongpath.cpp \
    animation/_moveto.cpp \
    animation/_movetopos.cpp \
    animation/_shift.cpp \
    animation/_showpartial.cpp \
    animation/_slide.cpp \
    animation/_solveranim.cpp \
    animation/_swappos.cpp \
    animation/_swayanim.cpp \
    animation/_transform.cpp \
    animation/_zoominempanim.cpp \
    atom/atom_basic.cpp \
    atom/atom_impl.cpp \
    atom/box.cpp \
    atom/colors_def.cpp \
    core/core.cpp \
    core/formula.cpp \
    core/formula_def.cpp \
    core/localized_num.cpp \
    core/macro.cpp \
    core/macro_def.cpp \
    core/macro_impl.cpp \
    core/parser.cpp \
    fonts/alphabet.cpp \
    fonts/font_basic.cpp \
    fonts/font_info.cpp \
    fonts/fonts.cpp \
    geometry/_arc.cpp \
    geometry/_bezier.cpp \
    geometry/_circle.cpp \
    geometry/_cns.cpp \
    geometry/_connector.cpp \
    geometry/_curvearrow.cpp \
    geometry/_geometry.cpp \
    geometry/_glyph.cpp \
    geometry/_hrule.cpp \
    geometry/_image.cpp \
    geometry/_line.cpp \
    geometry/_lottie.cpp \
    geometry/_movable.cpp \
    geometry/_nanosvg.cpp \
    geometry/_path.cpp \
    geometry/_polyarrow.cpp \
    geometry/_polygon.cpp \
    geometry/_rectangle.cpp \
    geometry/_sector.cpp \
    geometry/_shape.cpp \
    _graphicslib.cpp \
    _utility.cpp \
    geometry/_shapegrp.cpp \
    geometry/_stickfigure.cpp \
    geometry/_svg.cpp \
    geometry/_tex.cpp \
    geometry/_video.cpp \
    geometry/_vobject.cpp \
    geometry/eabbox.cpp \
    geometry/solver/_socircle.cpp \
    geometry/solver/_soline.cpp \
    geometry/solver/_sopoint.cpp \
    geometry/solver/_soshape.cpp \
    main/_ISession.cpp \
    main/_gsession.cpp \
    main/_session.cpp \
    main/_solver.cpp \
    main/eakeyframe.cpp \
    res/builtin/formula_mappings.res.cpp \
    res/builtin/glue.res.cpp \
    res/builtin/symbol_mapping.res.cpp \
    res/builtin/tex_param.res.cpp \
    res/builtin/tex_symbols.res.cpp \
    res/font/bi10.def.cpp \
    res/font/bx10.def.cpp \
    res/font/cmbsy10.def.cpp \
    res/font/cmbx10.def.cpp \
    res/font/cmbxti10.def.cpp \
    res/font/cmex10.def.cpp \
    res/font/cmmi10.def.cpp \
    res/font/cmmi10_unchanged.def.cpp \
    res/font/cmmib10.def.cpp \
    res/font/cmmib10_unchanged.def.cpp \
    res/font/cmr10.def.cpp \
    res/font/cmss10.def.cpp \
    res/font/cmssbx10.def.cpp \
    res/font/cmssi10.def.cpp \
    res/font/cmsy10.def.cpp \
    res/font/cmti10.def.cpp \
    res/font/cmti10_unchanged.def.cpp \
    res/font/cmtt10.def.cpp \
    res/font/dsrom10.def.cpp \
    res/font/eufb10.def.cpp \
    res/font/eufm10.def.cpp \
    res/font/i10.def.cpp \
    res/font/moustache.def.cpp \
    res/font/msam10.def.cpp \
    res/font/msbm10.def.cpp \
    res/font/r10.def.cpp \
    res/font/r10_unchanged.def.cpp \
    res/font/rsfs10.def.cpp \
    res/font/sb10.def.cpp \
    res/font/sbi10.def.cpp \
    res/font/si10.def.cpp \
    res/font/special1.def.cpp \
    res/font/ss10.def.cpp \
    res/font/stmary10.def.cpp \
    res/font/tt10.def.cpp \
    res/parser/font_parser.cpp \
    res/parser/formula_parser.cpp \
    res/reg/builtin_font_reg.cpp \
    res/reg/builtin_syms_reg.cpp \
    res/sym/amsfonts.def.cpp \
    res/sym/amssymb.def.cpp \
    res/sym/base.def.cpp \
    res/sym/special.def.cpp \
    res/sym/stmaryrd.def.cpp \
    rlottie/lottieanimation.cpp \
    rlottie/lottieanimation_capi.cpp \
    rlottie/lottieitem.cpp \
    rlottie/lottieitem_capi.cpp \
    rlottie/lottiekeypath.cpp \
    rlottie/lottieloader.cpp \
    rlottie/lottiemodel.cpp \
    rlottie/lottieparser.cpp \
    rlottie/lottieproxymodel.cpp \
    rlottie/v_ft_math.cpp \
    rlottie/v_ft_raster.cpp \
    rlottie/v_ft_stroker.cpp \
    rlottie/varenaalloc.cpp \
    rlottie/vbezier.cpp \
    rlottie/vbitmap.cpp \
    rlottie/vbrush.cpp \
    rlottie/vdasher.cpp \
    rlottie/vdebug.cpp \
    rlottie/vdrawable.cpp \
    rlottie/vdrawhelper.cpp \
    rlottie/vdrawhelper_common.cpp \
    rlottie/vdrawhelper_neon.cpp \
    rlottie/vdrawhelper_sse2.cpp \
    rlottie/velapsedtimer.cpp \
    rlottie/vimageloader.cpp \
    rlottie/vinterpolator.cpp \
    rlottie/vmatrix.cpp \
    rlottie/vpainter.cpp \
    rlottie/vpath.cpp \
    rlottie/vpathmesure.cpp \
    rlottie/vraster.cpp \
    rlottie/vrect.cpp \
    rlottie/vrle.cpp \
    rlottie/zip.cpp \
    svg/svg.cpp \
    xml/tinyxml2.cpp


HEADERS += \
    EaTrivial_global.h \
    _constants.h \
    _constants.h \
    _graphiclibqt.h \
    algorithm/_path.h \
    algorithm/_ratefunc.h \
    animation/_anim.h \
    animation/_changeclranim.h \
    animation/_dashanim.h \
    animation/_fadeout.h \
    animation/_movalongpath.h \
    animation/_moveto.h \
    animation/_movetopos.h \
    animation/_shift.h \
    animation/_showpartial.h \
    animation/_slide.h \
    animation/_solveranim.h \
    animation/_swappos.h \
    animation/_swayanim.h \
    animation/_transform.h \
    animation/_zoominempanim.h \
    atom/atom.h \
    atom/atom_basic.h \
    atom/atom_impl.h \
    atom/box.h \
    common.h \
    config.h \
    core/core.h \
    core/formula.h \
    core/macro.h \
    core/macro_impl.h \
    core/parser.h \
    fonts/alphabet.h \
    fonts/font_basic.h \
    fonts/font_info.h \
    fonts/font_reg.h \
    fonts/fonts.h \
    fonts/symbol_reg.h \
    fonts/tex_font.h \
    geometry/_arc.h \
    geometry/_bezier.h \
    geometry/_circle.h \
    geometry/_cns.h \
    geometry/_connector.h \
    geometry/_curvearrow.h \
    geometry/_geometry.h \
    geometry/_glyph.h \
    geometry/_hrule.h \
    geometry/_image.h \
    geometry/_line.h \
    geometry/_lottie.h \
    geometry/_movable.h \
    geometry/_nanosvg.h \
    geometry/_path.h \
    geometry/_polyarrow.h \
    geometry/_polygon.h \
    geometry/_rectangle.h \
    geometry/_sector.h \
    geometry/_shape.h \
    _graphicslib.h \
    _utility.h \
    geometry/_shapegrp.h \
    geometry/_stickfigure.h \
    geometry/_svg.h \
    geometry/_tex.h \
    geometry/_video.h \
    geometry/_vobject.h \
    geometry/eabbox.h \
    geometry/solver/_socircle.h \
    geometry/solver/_soline.h \
    geometry/solver/_sopoint.h \
    geometry/solver/_soshape.h \
    main/_ISession.h \
    main/_gsession.h \
    main/_session.h \
    main/_solver.h \
    main/eakeyframe.h \
    res/font_def.res.h \
    res/parser/font_parser.h \
    res/parser/formula_parser.h \
    res/reg/builtin_font_reg.h \
    res/reg/builtin_syms_reg.h \
    res/symbol_def.res.h \
    rlottie/animation.h \
    rlottie/config.h \
    rlottie/document.h \
    rlottie/lottiefiltermodel.h \
    rlottie/lottieitem.h \
    rlottie/lottiekeypath.h \
    rlottie/lottiemodel.h \
    rlottie/miniz.h \
    rlottie/rapidjson/allocators.h \
    rlottie/rapidjson/cursorstreamwrapper.h \
    rlottie/rapidjson/document.h \
    rlottie/rapidjson/encodedstream.h \
    rlottie/rapidjson/encodings.h \
    rlottie/rapidjson/error/en.h \
    rlottie/rapidjson/error/error.h \
    rlottie/rapidjson/filereadstream.h \
    rlottie/rapidjson/filewritestream.h \
    rlottie/rapidjson/fwd.h \
    rlottie/rapidjson/internal/biginteger.h \
    rlottie/rapidjson/internal/clzll.h \
    rlottie/rapidjson/internal/diyfp.h \
    rlottie/rapidjson/internal/dtoa.h \
    rlottie/rapidjson/internal/ieee754.h \
    rlottie/rapidjson/internal/itoa.h \
    rlottie/rapidjson/internal/meta.h \
    rlottie/rapidjson/internal/pow10.h \
    rlottie/rapidjson/internal/regex.h \
    rlottie/rapidjson/internal/stack.h \
    rlottie/rapidjson/internal/strfunc.h \
    rlottie/rapidjson/internal/strtod.h \
    rlottie/rapidjson/internal/swap.h \
    rlottie/rapidjson/istreamwrapper.h \
    rlottie/rapidjson/memorybuffer.h \
    rlottie/rapidjson/memorystream.h \
    rlottie/rapidjson/msinttypes/inttypes.h \
    rlottie/rapidjson/msinttypes/stdint.h \
    rlottie/rapidjson/ostreamwrapper.h \
    rlottie/rapidjson/pointer.h \
    rlottie/rapidjson/prettywriter.h \
    rlottie/rapidjson/rapidjson.h \
    rlottie/rapidjson/reader.h \
    rlottie/rapidjson/schema.h \
    rlottie/rapidjson/stream.h \
    rlottie/rapidjson/stringbuffer.h \
    rlottie/rapidjson/writer.h \
    rlottie/rlottie.h \
    rlottie/rlottie_capi.h \
    rlottie/rlottiecommon.h \
    rlottie/v_ft_math.h \
    rlottie/v_ft_raster.h \
    rlottie/v_ft_stroker.h \
    rlottie/v_ft_types.h \
    rlottie/varenaalloc.h \
    rlottie/vbezier.h \
    rlottie/vbitmap.h \
    rlottie/vbrush.h \
    rlottie/vcowptr.h \
    rlottie/vdasher.h \
    rlottie/vdebug.h \
    rlottie/vdrawable.h \
    rlottie/vdrawhelper.h \
    rlottie/velapsedtimer.h \
    rlottie/vglobal.h \
    rlottie/vimageloader.h \
    rlottie/vinterpolator.h \
    rlottie/vline.h \
    rlottie/vmatrix.h \
    rlottie/vpainter.h \
    rlottie/vpath.h \
    rlottie/vpathmesure.h \
    rlottie/vpoint.h \
    rlottie/vraster.h \
    rlottie/vrect.h \
    rlottie/vrle.h \
    rlottie/vsharedptr.h \
    rlottie/vtaskqueue.h \
    rlottie/zip.h \
    svg/svg.h \
    utils/constants.h \
    utils/dlist.h \
    utils/eautility.h \
    utils/exceptions.h \
    utils/indexed_arr.h \
    utils/log.h \
    utils/nums.h \
    utils/rtree.h \
    utils/string_utils.h \
    utils/utf.h \
    xml/tinyxml2.h


# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target

#win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../build-EaMagic-Desktop_Qt_5_15_2_MinGW_32_bit-Debug/release/ -lEaMagic
#else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../build-EaMagic-Desktop_Qt_5_15_2_MinGW_32_bit-Debug/debug/ -lEaMagic
#else:unix: LIBS += -L$$PWD/../build-EaMagic-Desktop_Qt_5_15_2_MinGW_32_bit-Debug/ -lEaMagic

#INCLUDEPATH += $$PWD/../EaMagic
#DEPENDPATH += $$PWD/../EaMagic

#win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../build-EaMagic-Desktop_Qt_5_15_5_shared_MinGW_w64_MINGW32_MSYS2-Release/release/ -lEaMagic.dll
#else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../build-EaMagic-Desktop_Qt_5_15_2_MinGW_32_bit-Debug/debug/ -lEaMagic.dll
#else:unix: LIBS += -L$$PWD/../build-EaMagic-Desktop_Qt_5_15_5_shared_MinGW_w64_MINGW32_MSYS2-Release/ -lEaMagic.dll

#INCLUDEPATH += $$PWD/../EaMagic
#DEPENDPATH += $$PWD/../EaMagic
