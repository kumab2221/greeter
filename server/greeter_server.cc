#include <iostream>
#include <memory>
#include <string>

#include <grpcpp/grpcpp.h>
#include "gen/greeter.grpc.pb.h"

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::ServerReader;
using grpc::ServerReaderWriter;
using grpc::ServerWriter;
using grpc::Status;

class GreeterServiceImpl final : public demo::Greeter::Service {
    Status SayHello(ServerContext* , const demo::HelloRequest* req, demo::HelloReply* res) override {
        res->set_message("Hello " + req->name());
        return Status::OK;
    }

    Status SayHelloRepeatedly(ServerContext* , const demo::HelloRequest* req, ServerWriter<demo::HelloReply>* writer) override {
        for(int i=0; i<req->count(); ++i){
            demo::HelloReply res;
            res.set_message("Hello #" + std::to_string(i) + " " + req->name());
            if(!writer->Write(res)) break;
        }
        return Status::OK;
    }

    Status SayHelloToMany(ServerContext*, ServerReader<demo::HelloRequest>* reader, demo::HelloReply* res) override {
        std::string names;
        demo::HelloRequest req;
        while(reader->Read(&req)){
            if(!names.empty()) names += ", ";
            names += req.name();
        }
        res->set_message("Hello " + names);
        return Status::OK;
    }

    Status chat(ServerContext* , ServerReaderWriter<demo::HelloReply, demo::HelloRequest>* stream) override {
        demo::HelloRequest req;
        while(stream->Read(&req)){
            demo::HelloReply res;
            res.set_message("Echo: " + req.name());
            stream->Write(res);
        }
        return Status::OK;
    }
};

int main(int argc, char* argv[]){
    std::string addr{"0.0.0.0:50051"}; 
    GreeterServiceImpl service;

    ServerBuilder builder;
    builder.AddListeningPort(addr, grpc::InsecureServerCredentials());

    builder.RegisterService(&service);

    std::unique_ptr<Server> server(builder.BuildAndStart());
    std::cout << "Server Listening on " << addr << std::endl;
    server->Wait();
    return 0;
}