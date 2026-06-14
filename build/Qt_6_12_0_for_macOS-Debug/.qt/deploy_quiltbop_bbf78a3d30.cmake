include("/Users/randy/quilting/quilteditor/build/Qt_6_12_0_for_macOS-Debug/.qt/QtDeploySupport.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/quiltbop-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase;qtdeclarative")

qt6_deploy_runtime_dependencies(
    EXECUTABLE "QuiltBop.app"
    NO_TRANSLATIONS
)
