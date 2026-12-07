# Applies NKB.rdef (icon, signature, version, app flags) to the renkubasic
# executable. Called from CMakeLists.txt as a post-build step.
#
# This is a convenience, not a build requirement: every failure below only
# warns, so that a problem with rc, xres or the rdef itself can never stop the
# interpreter from building.

foreach(variable RC XRES RDEF RSRC EXECUTABLE)
  if(NOT DEFINED ${variable})
    message(WARNING
      "ApplyResources.cmake: ${variable} not given, NKB.rdef not applied")
    return()
  endif()
endforeach()

execute_process(
  COMMAND "${RC}" -o "${RSRC}" "${RDEF}"
  RESULT_VARIABLE rcResult
  ERROR_VARIABLE rcError
)
if(NOT rcResult EQUAL 0)
  message(WARNING "rc could not compile ${RDEF}: ${rcError}")
  return()
endif()

execute_process(
  COMMAND "${XRES}" -o "${EXECUTABLE}" "${RSRC}"
  RESULT_VARIABLE xresResult
  ERROR_VARIABLE xresError
)
if(NOT xresResult EQUAL 0)
  message(WARNING "xres could not add ${RSRC} to ${EXECUTABLE}: ${xresError}")
endif()
