cmake_minimum_required(VERSION 3.16)
project(grpc_demo CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- ここが方式によって変わる ---
# A (apt) / B (~/.local ビルド) 共通:
find_package(Protobuf REQUIRED)
find_package(gRPC     CONFIG REQUIRED)

# C (FetchContent) の場合は上記の代わりに FetchContent_MakeAvailable(gRPC) を書く
# --------------------------------

# 生成プラグインのパス(方式によらず同じ書き方)
set(_PROTOBUF_PROTOC      $<TARGET_FILE:protobuf::protoc>)
set(_GRPC_CPP_PLUGIN_EXE  $<TARGET_FILE:gRPC::grpc_cpp_plugin>)

# .proto を生成ルールに登録
set(PROTO_FILE ${CMAKE_SOURCE_DIR}/proto/greeter.proto)
set(GEN_DIR    ${CMAKE_BINARY_DIR}/gen)
file(MAKE_DIRECTORY ${GEN_DIR})

set(GEN_SRCS
    ${GEN_DIR}/greeter.pb.cc
    ${GEN_DIR}/greeter.pb.h
    ${GEN_DIR}/greeter.grpc.pb.cc
    ${GEN_DIR}/greeter.grpc.pb.h)

add_custom_command(
  OUTPUT  ${GEN_SRCS}
  COMMAND ${_PROTOBUF_PROTOC}
          --cpp_out=${GEN_DIR}
          --grpc_out=${GEN_DIR}
          --plugin=protoc-gen-grpc=${_GRPC_CPP_PLUGIN_EXE}
          -I ${CMAKE_SOURCE_DIR}/proto
          ${PROTO_FILE}
  DEPENDS ${PROTO_FILE})

# 共有ライブラリ化(サーバ/クライアントから使う)
add_library(greeter_proto STATIC ${GEN_SRCS})
target_include_directories(greeter_proto PUBLIC ${CMAKE_BINARY_DIR})
target_link_libraries(greeter_proto PUBLIC
    protobuf::libprotobuf
    gRPC::grpc++)

# サーバ
add_executable(greeter_server server/greeter_server.cc)
target_link_libraries(greeter_server PRIVATE greeter_proto)

# クライアント
add_executable(greeter_client client/greeter_client.cc)
target_link_libraries(greeter_client PRIVATE greeter_proto)