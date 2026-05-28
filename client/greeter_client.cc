#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include <grpcpp/grpcpp.h>
#include "gen/greeter.grpc.pb.h"

using grpc::Channel;
using grpc::ClientContext;
using grpc::ClientReader;
using grpc::ClientReaderWriter;
using grpc::ClientWriter;
using grpc::Status;

class GreeterClient {
    public:
        explicit GreeterClient(std::shared_ptr<Channel> ch)
            : stub_(demo::Greeter::NewStub(ch)){}
        
        std::string SayHello(const std::string& name) {
            demo::HelloRequest req;
            req.set_name(name);

            demo::HelloReply res;
            ClientContext ctx;
            ctx.set_deadline(std::chrono::system_clock::now() + std::chrono::seconds(1));
            auto st = stub_->SayHello(&ctx, req, &res);
            if(!st.ok()){
                return "RPC failed: " + st.error_message();
            }
            return res.message();
        }

        void SayHelloRepeatedly(const std::string& name, int n){
            demo::HelloRequest req;
            req.set_name(name);
            req.set_count(n);

            ClientContext ctx;
            std::unique_ptr<ClientReader<demo::HelloReply>> reader(stub_->SayHelloRepeatedly(&ctx, req));

            demo::HelloReply res;
            while(reader->Read(&res)){
                std::cout << res.message() << std::endl;
            }
            Status st = reader->Finish();
            if(!st.ok()){
                std::cerr << "stream Failed: " << st.error_message() << std::endl;
            }
        }

        std::string SayHelloToMany(const std::vector<std::string>& names){
            demo::HelloReply res;
            ClientContext ctx;
            std::unique_ptr<ClientWriter<demo::HelloRequest>> writer(stub_->SayHelloToMany(&ctx, &res));
            for (const auto& n : names){
                demo::HelloRequest req;
                req.set_name(n);
                if(!writer->Write(req)){
                    break;
                }
            }
            writer->WritesDone();
            Status st = writer->Finish();
            if(!st.ok()){
                return "RPC failed: " + st.error_message();
            }
            return res.message();
        }

        void Chat(const std::vector<std::string>& names){
            ClientContext ctx;
            std::shared_ptr<ClientReaderWriter<demo::HelloRequest, demo::HelloReply>> stream(stub_->chat(&ctx));

            // 送信スレッド
            std::thread sender([&] {
                for (const auto& n: names){
                    demo::HelloRequest req;
                    req.set_name(n);
                    stream->Write(req);
                }
                stream->WritesDone();
            });

            // 受信スレッド
            demo::HelloReply res;
            while(stream->Read(&res)){
                std::cout << res.message() << std::endl;
            }

            sender.join();
            Status st = stream->Finish();
            if(!st.ok()){
                std::cerr << "stream Failed: " << st.error_message() << std::endl;
            }
        }

        private:
            std::unique_ptr<demo::Greeter::Stub> stub_;
};

int main(){
    GreeterClient cli(grpc::CreateChannel("localhost:50051", grpc::InsecureChannelCredentials()));

    std::cout << cli.SayHello("Kuma") << std::endl;

    cli.SayHelloRepeatedly("Kuma", 3);
    std::cout << cli.SayHelloToMany({"Alice", "Bob", "Charlie"}) << std::endl;

    cli.Chat({"Alice", "Bob", "Charlie"});
    return 0;
}