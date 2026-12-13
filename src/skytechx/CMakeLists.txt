# SkytechX Nova - main application target (skytechx_nova)
#
# Defines the executable with the application sources in src/skytechx/. The other
# folders (include, ui, core, de404, ...) add their files to this target from
# their own CMakeLists.txt, see the top-level CMakeLists.txt.

set(SKYTECH_SOURCES
    main.cpp
    mainwindow.cpp
    cmapview.cpp
    tycho.cpp
    cgscreg.cpp
    cstarrenderer.cpp
    transform.cpp
    Gsc.cpp
    jd.cpp
    cskpainter.cpp
    skymap.cpp
    skmath.cpp
    setting.cpp
    cabout.cpp
    constellation.cpp
    precess.cpp
    cgrid.cpp
    cdso.cpp
    cloadingdlg.cpp
    cshape.cpp
    cscanrender.cpp
    cstatusbar.cpp
    cppmxl.cpp
    mapobj.cpp
    cfits.cpp
    cbkimages.cpp
    castro.cpp
    csetjd.cpp
    csettime.cpp
    cdeltat.cpp
    cobjfillinfo.cpp
    clvqinfo.cpp
    smap.cpp
    cobjinfo.cpp
    cdlgsrchstarname.cpp
    cdsocomnamesearch.cpp
    cplanetrenderer.cpp
    csearch.cpp
    csetposition.cpp
    cmilkyway.cpp
    ctristatebutton.cpp
    cconsole.cpp
    cdaynight.cpp
    csohoimg.cpp
    cimageview.cpp
    curlfile.cpp
    cplanetvis.cpp
    cmooncal.cpp
    crts.cpp
    cchartedit.cpp
    cdssdlg.cpp
    cmultiprogress.cpp
    cdownload.cpp
    cwpossel.cpp
    ctextsel.cpp
    cteleplug.cpp
    cselteleplug.cpp
    cdrawing.cpp
    cseltelefield.cpp
    cimagemanip.cpp
    csatxyz.cpp
    casterdlg.cpp
    castcomsearch.cpp
    cdownloadmpc.cpp
    csavetm.cpp
    crestoretm.cpp
    casteredit.cpp
    clineeditcomp.cpp
    cdailyev.cpp
    cwposmap.cpp
    mlibration.cpp
    csatevents.cpp
    cgalery.cpp
    cdb.cpp
    ctychosearch.cpp
    ccomdlg.cpp
    ccomedit.cpp
    cobjtracking.cpp
    background.cpp
    ctracklist.cpp
    clunarfeatures.cpp
    clfmodel.cpp
    cfontcolordlg.cpp
    clinecolordlg.cpp
    cteleeditdlg.cpp
    cdbstarsdlg.cpp
    cwaitlogo.cpp
    csimplelist.cpp
    cplnsearch.cpp
    cinserttext.cpp
    cinsertfrmfield.cpp
    czoombar.cpp
    cstylesel.cpp
    csetting.cpp
    cfontcolorbutton.cpp
    cpushcolorbutton.cpp
    cframegradient.cpp
    cfrmedit.cpp
    Usno2A.cpp
    cinsertcircle.cpp
    cephlist.cpp
    cephtable.cpp
    dsoplug.cpp
    cgeohash.cpp
    cpolarishourangle.cpp
    CRADecSpinBox.cpp
    ctimewidget.cpp
    cdsocatalogue.cpp
    cpixmapwidget.cpp
    cgetprofile.cpp
    cdsogalerylist.cpp
    csethorizon.cpp
    csellanguage.cpp
    clistwidget.cpp
    ctimelapsepref.cpp
    cxmlsimplemapparser.cpp
    csolarsystem.cpp
    csearchconst.cpp
    ctimedialog.cpp
    cearthmapview.cpp
    cdrawinglist.cpp
    cdemonstration.cpp
    csignspinbox.cpp
    cplanetaltitude.cpp
    cweather.cpp
    ceditsearch.cpp
    csaveimage.cpp
    cnamemagview.cpp
    ctipofday.cpp
    caddcustomobject.cpp
    cucac4.cpp
    csgp4.cpp
    csatellitedlg.cpp
    csatellitesearch.cpp
    csearchwidget.cpp
    clog.cpp
    csearchdsocat.cpp
    cversioncheck.cpp
    cgamepad.cpp
    chorizoneditor.cpp
    chorizonwidget.cpp
    csatelliteevent.cpp
    creleseinfo.cpp
    suntexture.cpp
    cdssmanager.cpp
    c3dsolar.cpp
    c3dsolarwidget.cpp
    cbinocular.cpp
    cbinocularedit.cpp
    skmapcontrol.cpp
    cinsertfinder.cpp
    cfinderedit.cpp
    dssheaderdialog.cpp
    cdownloadfile.cpp
    moonlessnightsdlg.cpp
    systemsettings.cpp
    xmlattrparser.cpp
    nutation.cpp
    smartlabeling.cpp
    clunarfeaturessearch.cpp
    cplanetsize.cpp
    usnob1.cpp
    urat1.cpp
    cstarexample.cpp
    cadvsearch.cpp
    nomad.cpp
    skwatch.cpp
    soundmanager.cpp
    skserver.cpp
    astcomdowntypedlg.cpp
    skprogressdialog.cpp
    cchartdialog.cpp
    chistogram.cpp
    cmeteorshower.cpp
    choreditorwidget.cpp
    gcvs.cpp
    healpix.cpp
    pixcache.cpp
    hipspropertiesdialog.cpp
    votheaderlist.cpp
    vocatalogparser.cpp
    vocatalogheaderparser.cpp
    votdataheaderlist.cpp
    votdataselectorwidget.cpp
    votdataeditor.cpp
    vocatalog.cpp
    vocatalogdataparser.cpp
    vocatalogrenderer.cpp
    vocatalogmanager.cpp
    vocatalogmanagerdialog.cpp
    votpreviewdialog.cpp
    sunspotsdialog.cpp
    skstopwatchctrl.cpp
    variablestarsdialog.cpp
    twilightdialog.cpp
    checkcombobox.cpp
    planetreport.cpp
    lunarphase.cpp
    cdssopendialog.cpp
    colongitude.cpp
    cucac5.cpp
    chipsadjustment.cpp
    shortcutdialog.cpp
)



qt_add_executable(skytechx_nova WIN32
    ${SKYTECH_SOURCES}
    ${PROJECT_SOURCE_DIR}/resource.qrc
)

if(WIN32)
    target_sources(skytechx_nova PRIVATE ${PROJECT_SOURCE_DIR}/skytech_rc.rc)
endif()

set_target_properties(skytechx_nova PROPERTIES
    AUTOUIC ON
    # keep the executable in the top of the build tree
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
    AUTOMOC ON
    AUTORCC ON
)

# The project root is on the include path for includes such as "core/skcore.h".
# Every subdirectory adds its own folder (see its CMakeLists.txt).
target_include_directories(skytechx_nova PRIVATE ${PROJECT_SOURCE_DIR})

target_compile_definitions(skytechx_nova PRIVATE _USE_OMP NOMINMAX)

target_link_libraries(skytechx_nova PRIVATE
    Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Network Qt6::Xml Qt6::Sql
    Qt6::PrintSupport Qt6::Multimedia Qt6::Charts Qt6::Qml
    OpenMP::OpenMP_CXX
)

if(WIN32)
    target_link_libraries(skytechx_nova PRIVATE winmm)
endif()

if(MSVC)
    # Same options as the original qmake project:
    #   /GS-  disable buffer security check   /GA  optimize for Windows application
    target_compile_options(skytechx_nova PRIVATE
        /utf-8 /permissive-
        $<$<CONFIG:Release,RelWithDebInfo>:/O2 /GS- /GA>)
endif()

# Translations: "cmake --build build --target update_translations" runs lupdate,
# "release_translations_in_tree" regenerates the .qm files in the language/
# folder of the source tree. The program loads them at run time from ../languages/ (relative to
# the folder with the executable), see install() below.
if(TARGET Qt6::lrelease)
    qt_add_translations(skytechx_nova
        TS_FILES
            ${PROJECT_SOURCE_DIR}/language/english.ts
            ${PROJECT_SOURCE_DIR}/language/cesky.ts
            ${PROJECT_SOURCE_DIR}/language/slovensky.ts
        QM_FILES_OUTPUT_VARIABLE SKYTECH_QM_FILES
        LUPDATE_OPTIONS -locations relative
        NO_GENERATE_PLURALS_TS_FILE)
    add_custom_target(release_translations_in_tree
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SKYTECH_QM_FILES} ${PROJECT_SOURCE_DIR}/language
        DEPENDS release_translations
        COMMENT "Copying .qm files into the source tree")
    # Compile the translations on every build and copy them into
    # <build>/languages so the program can be run straight from the build dir.
    add_custom_target(copy_translations_to_build ALL
        COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/languages
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SKYTECH_QM_FILES} ${CMAKE_BINARY_DIR}/languages
        COMMENT "Copying .qm files into ${CMAKE_BINARY_DIR}/languages")
    add_dependencies(copy_translations_to_build release_translations)
    add_dependencies(skytechx_nova copy_translations_to_build)
endif()

# Optional: deploy Qt runtime next to the executable (Windows)
if(WIN32)
    get_target_property(_qmake Qt6::qmake IMPORTED_LOCATION)
    get_filename_component(_qtbin "${_qmake}" DIRECTORY)
    find_program(WINDEPLOYQT windeployqt HINTS "${_qtbin}")
    if(COPY_QT_LIBS)
        if(NOT WINDEPLOYQT)
            message(FATAL_ERROR "COPY_QT_LIBS is ON, but windeployqt was not found")
        endif()
        add_custom_command(TARGET skytechx_nova POST_BUILD
            COMMAND "${WINDEPLOYQT}" --no-translations
                --$<IF:$<CONFIG:Debug>,debug,release>
                "$<TARGET_FILE:skytechx_nova>"
            COMMENT "Copying Qt runtime libraries next to skytechx_nova")
    endif()
    if(WINDEPLOYQT)
        add_custom_target(deploy
            COMMAND "${WINDEPLOYQT}" --no-translations $<TARGET_FILE:skytechx_nova>
            DEPENDS skytechx_nova
            COMMENT "Running windeployqt")
    endif()
endif()

install(TARGETS skytechx_nova RUNTIME DESTINATION bin)
install(FILES
    ${PROJECT_SOURCE_DIR}/language/english.qm
    ${PROJECT_SOURCE_DIR}/language/cesky.qm
    ${PROJECT_SOURCE_DIR}/language/slovensky.qm
    DESTINATION languages)
