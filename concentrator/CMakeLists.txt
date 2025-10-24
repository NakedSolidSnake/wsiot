cmake_minimum_required(VERSION 3.7.0)
project (concentrator)

set (CMAKE_C_FLAGS "-D_GNU_SOURCE -Wall -std=c99")
set (CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set (LIBRARY_OUTPUT_PATH ${CMAKE_BINARY_DIR}/lib)
set (CMAKE_BUILD_TYPE Debug)

add_executable (concentrator "")
target_link_libraries (concentrator PUBLIC sat)

target_sources (concentrator
  PUBLIC
  ${CMAKE_CURRENT_LIST_DIR}/src/config/config.c
  ${CMAKE_CURRENT_LIST_DIR}/src/repositories/repository_csv.c
  ${CMAKE_CURRENT_LIST_DIR}/src/controllers/web/handlers/web_handlers_sensors.c
  ${CMAKE_CURRENT_LIST_DIR}/src/controllers/data_provider/sensor_message_serializer.c
  ${CMAKE_CURRENT_LIST_DIR}/src/controllers/web/utils/web_utils.c
  ${CMAKE_CURRENT_LIST_DIR}/src/repositories/repository.c
  ${CMAKE_CURRENT_LIST_DIR}/src/domain/services/service.c
  ${CMAKE_CURRENT_LIST_DIR}/src/domain/models/sensor.c
  ${CMAKE_CURRENT_LIST_DIR}/src/domain/models/sensor_type.c
  ${CMAKE_CURRENT_LIST_DIR}/src/controllers/data_provider/sensor_message_deserializer.c
  ${CMAKE_CURRENT_LIST_DIR}/src/controllers/dtos/sensor_message.c
  ${CMAKE_CURRENT_LIST_DIR}/src/controllers/udp/events/udp_events.c
  ${CMAKE_CURRENT_LIST_DIR}/src/controllers/udp/udp_controller.c
  ${CMAKE_CURRENT_LIST_DIR}/src/controllers/web/handlers/web_handlers_index.c
  ${CMAKE_CURRENT_LIST_DIR}/src/controllers/web/web_controller.c 
  ${CMAKE_CURRENT_LIST_DIR}/src/application.c
  ${CMAKE_CURRENT_LIST_DIR}/src/main.c
)

target_include_directories (concentrator
  PUBLIC
  ${CMAKE_CURRENT_LIST_DIR}/include
  ${CMAKE_CURRENT_LIST_DIR}/src/controllers/udp
  ${CMAKE_CURRENT_LIST_DIR}/src/controllers/udp/events
  ${CMAKE_CURRENT_LIST_DIR}/src/controllers/web
  ${CMAKE_CURRENT_LIST_DIR}/src/controllers/web/handlers
  ${CMAKE_CURRENT_LIST_DIR}/src/controllers/data_provider
  ${CMAKE_CURRENT_LIST_DIR}/src/controllers/dtos
  ${CMAKE_CURRENT_LIST_DIR}/src/domain/models
  ${CMAKE_CURRENT_LIST_DIR}/src/domain/services
  ${CMAKE_CURRENT_LIST_DIR}/src/repositories
  ${CMAKE_CURRENT_LIST_DIR}/src/controllers/web/utils
  ${CMAKE_CURRENT_LIST_DIR}/src/config
)

install (TARGETS concentrator DESTINATION bin)