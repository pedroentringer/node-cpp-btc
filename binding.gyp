{
  "targets": [
    {
      "target_name": "indexer",
      "sources": [
        "native/binary.cpp",
        "native/address.cpp",
        "native/block_subscriber.cpp",
        "native/js_conversion.cpp",
        "native/parsers/block_parser.cpp",
        "native/parsers/transaction_parser.cpp",
        "native/binding.cpp"
      ],
      "cflags_cc": [
        "-std=c++17",
        "-fexceptions"
      ],
      "xcode_settings": {
        "CLANG_CXX_LIBRARY": "libc++",
        "GCC_ENABLE_CPP_EXCEPTIONS": "YES",
        "CLANG_ENABLE_CPP_EXCEPTIONS": "YES"
      },
      "conditions": [
        [ 'OS=="mac"', {
          "xcode_settings": {
            "GCC_ENABLE_CPP_EXCEPTIONS": "YES",
            "CLANG_ENABLE_CPP_EXCEPTIONS": "YES"
          }
        }]
      ],
      "include_dirs": [
        "<!@(node -p \"require('node-addon-api').include\")",
        "/opt/homebrew/opt/cppzmq/include",
        "/opt/homebrew/opt/zeromq/include",
        "/opt/homebrew/opt/openssl@3/include"
      ],
      "libraries": [
        "-L/opt/homebrew/opt/zeromq/lib",
        "-L/opt/homebrew/opt/openssl@3/lib",
        "-lzmq",
        "-lcrypto"
      ],
      "dependencies": [
        "<!(node -p \"require('node-addon-api').gyp\")"
      ],
      "defines": [ "NAPI_CPP_EXCEPTIONS" ]
    }
  ]
}
