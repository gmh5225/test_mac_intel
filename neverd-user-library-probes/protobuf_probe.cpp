#include <google/protobuf/message_lite.h>

int main() {
  google::protobuf::ShutdownProtobufLibrary();
  return 0;
}
