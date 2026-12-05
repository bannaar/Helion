include(GNUInstallDirs)
if(HELION_PACKAGE_FLAVOR STREQUAL "server")
  set(HELION_DOC_PACKAGE_NAME helion-server)
elseif(HELION_PACKAGE_FLAVOR STREQUAL "client")
  set(HELION_DOC_PACKAGE_NAME helion-client)
else()
  set(HELION_DOC_PACKAGE_NAME helion)
endif()
if(HELION_BUILD_SERVER)
  install(PROGRAMS scripts/helion-dev-cert scripts/helion-service-status DESTINATION ${CMAKE_INSTALL_BINDIR})
  install(FILES assets/helion-server.service assets/helion-maintenance.service assets/helion-maintenance.timer
    DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/helion-server/examples)
endif()
if(HELION_BUILD_CLIENT AND HELION_BUILD_SERVER)
  install(PROGRAMS scripts/helion-play DESTINATION ${CMAKE_INSTALL_BINDIR})
  install(FILES assets/helion.desktop DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
  install(FILES assets/helion.svg DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps)
elseif(HELION_BUILD_CLIENT)
  install(PROGRAMS scripts/helion-client-launch DESTINATION ${CMAKE_INSTALL_BINDIR})
  install(FILES assets/helion-client.desktop
    DESTINATION ${CMAKE_INSTALL_DATADIR}/applications RENAME helion.desktop)
  install(FILES assets/helion.svg DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps)
endif()
set(HELION_PACKAGE_DOCS README.md ${PROJECT_SOURCE_DIR}/docs/native-install.md
  ${PROJECT_SOURCE_DIR}/docs/companion-auth.md
  ${PROJECT_SOURCE_DIR}/docs/release-deployment.md
  ${PROJECT_SOURCE_DIR}/docs/private-test-admin.md
  ${PROJECT_SOURCE_DIR}/docs/PROJECT_STATE.md
  ${PROJECT_SOURCE_DIR}/docs/compaq610-server-elitebook-client.md)
if(HELION_BUILD_SERVER)
  list(APPEND HELION_PACKAGE_DOCS ${PROJECT_SOURCE_DIR}/docs/native-server.md
    ${PROJECT_SOURCE_DIR}/docs/production-operations.md)
endif()
if(HELION_BUILD_CLIENT)
  list(APPEND HELION_PACKAGE_DOCS ${PROJECT_SOURCE_DIR}/docs/native-client.md)
endif()
install(FILES ${HELION_PACKAGE_DOCS}
  DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/${HELION_DOC_PACKAGE_NAME})
install(FILES ${PROJECT_SOURCE_DIR}/docs/development/BATCH14_PROTOCOL.md
  DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/${HELION_DOC_PACKAGE_NAME}/development)
install(FILES ${PROJECT_BINARY_DIR}/generated/release-manifest.json
  DESTINATION ${CMAKE_INSTALL_DATADIR}/helion/${HELION_PACKAGE_FLAVOR})
if(HELION_BUILD_SERVER)
  install(PROGRAMS scripts/helion-release-check DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()
# Preserve source-relative documentation links in installed packages. Existing
# flat guide paths remain for compatibility with earlier installers/operators.
install(DIRECTORY ${PROJECT_SOURCE_DIR}/docs/
  DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/${HELION_DOC_PACKAGE_NAME}/docs
  FILES_MATCHING PATTERN "*.md" PATTERN "*.txt" PATTERN "*.docx" PATTERN "*.png")
install(FILES ${PROJECT_SOURCE_DIR}/README.md
  DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/${HELION_DOC_PACKAGE_NAME})
install(FILES README.md DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/${HELION_DOC_PACKAGE_NAME}/native)
install(FILES ${PROJECT_SOURCE_DIR}/screenshots/native-mining.png
  ${PROJECT_SOURCE_DIR}/screenshots/station.png ${PROJECT_SOURCE_DIR}/screenshots/approach.png
  DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/${HELION_DOC_PACKAGE_NAME}/screenshots)
configure_file(package_docs.cmake.in ${PROJECT_BINARY_DIR}/generated/package-docs.cmake @ONLY)
install(SCRIPT ${PROJECT_BINARY_DIR}/generated/package-docs.cmake)
