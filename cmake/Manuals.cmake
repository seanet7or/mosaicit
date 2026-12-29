# qhelpgenerator resolves the .qch registration, icon and about text relative
# to the .qhcp. Recreate only that layout under the build directory.
set(manual_src "${CMAKE_CURRENT_SOURCE_DIR}/doc/end-user")
set(manual_build "${CMAKE_CURRENT_BINARY_DIR}/generated/doc/end-user")
configure_file(appiconwin.ico "${manual_build}/../../appiconwin.ico" COPYONLY)
configure_file("${manual_src}/about_engl.txt" "${manual_build}/about_engl.txt" COPYONLY)

function(mosaicit_manual name language)
    file(GLOB_RECURSE pages CONFIGURE_DEPENDS "${manual_src}/html/${language}/*")
    configure_file("${manual_src}/${name}.qhcp" "${manual_build}/${name}.qhcp" COPYONLY)
    add_custom_command(
        OUTPUT "${manual_build}/${name}.qch" "${manual_build}/${name}.qhc"
        COMMAND Qt6::qhelpgenerator "${manual_src}/${name}.qhp" -o "${name}.qch"
        COMMAND Qt6::qhelpgenerator "${name}.qhcp" -o "${name}.qhc"
        WORKING_DIRECTORY "${manual_build}"
        DEPENDS ${pages} "${manual_src}/${name}.qhp" "${manual_build}/${name}.qhcp"
                "${manual_build}/about_engl.txt" "${manual_build}/../../appiconwin.ico"
        VERBATIM
    )
endfunction()

mosaicit_manual(doc_de ger)
mosaicit_manual(docengl engl)
set(manual_files
    "${manual_build}/doc_de.qch" "${manual_build}/doc_de.qhc"
    "${manual_build}/docengl.qch" "${manual_build}/docengl.qhc"
)
add_custom_target(mosaicit_manuals
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/help"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different ${manual_files} "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/help"
    DEPENDS ${manual_files}
    VERBATIM
)
