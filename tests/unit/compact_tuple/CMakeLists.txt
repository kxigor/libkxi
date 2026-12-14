add_gtest(CompactTuple_Core
  SOURCES core.cpp
  LIBRARIES
    project_coverage
    libkxi
)

add_gtest(CompactTuple_Ops
  SOURCES ops.cpp
  LIBRARIES
    project_coverage
    libkxi
)
