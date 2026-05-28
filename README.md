# gRPC Greeter Demo (C++)

gRPC の4種類の通信方式をすべて実装したデモプロジェクトです。

## 通信方式

| RPC | 方式 | 説明 |
|-----|------|------|
| `SayHello` | Unary | 1リクエスト → 1レスポンス |
| `SayHelloRepeatedly` | Server Streaming | 1リクエスト → 複数レスポンス |
| `SayHelloToMany` | Client Streaming | 複数リクエスト → 1レスポンス |
| `chat` | Bidirectional Streaming | 複数リクエスト → 複数レスポンス |

## ディレクトリ構成

```
.
├── proto/
│   └── greeter.proto       # サービス定義
├── server/
│   └── greeter_server.cc   # サーバー実装
├── client/
│   └── greeter_client.cc   # クライアント実装
└── CMakeLists.txt
```

## 依存

```bash
sudo apt install libprotobuf-dev protobuf-compiler libgrpc++-dev protobuf-compiler-grpc
```

## ビルド

```bash
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
```

## 実行

ターミナルを2つ開いて実行します。

```bash
# サーバー
./build/greeter_server

# クライアント（別ターミナル）
./build/greeter_client
```
