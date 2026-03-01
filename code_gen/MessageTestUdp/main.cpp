#include <iostream>
#include <cstring>
#include "MessageService.h"

using namespace protocol_parser;

/*
    给用户提供的使用示例代码，用户需要根据这个示例代码，实现自己的业务逻辑。
    主要给用户提供的是动态链接库。
*/

int main() {
    MessageService service;

    // =================================================================
    // 场景 1：注册回调，dispatch 自动触发
    // =================================================================
    std::cout << "=== 场景 1: 注册回调 ===" << std::endl;

    service.on_unsignedint9([](const NewMessage_unsignedInt_9_Result& msg) {
        std::cout << "[回调] UnsignedInt9: "
                  << "1byte=" << static_cast<int>(msg.unsignedInt_1byte)
                  << ", 2byte=" << msg.unsignedInt_2byte
                  << std::endl;
    });

    service.on_float1([](const NewMessage_float_1_Result& msg) {
        std::cout << "[回调] Float1: "
                  << "4byte=" << msg.float_4byte
                  << ", 8byte=" << msg.float_8byte
                  << std::endl;
    });

    service.on_float4([](const NewMessage_float_4_Result& msg) {
        std::cout << "[回调] Float4: "
                  << "4byte=" << msg.float_4byte
                  << ", 8byte=" << msg.float_8byte
                  << std::endl;
    });

    // 兜底回调
    service.on_unknown([](uint16_t msg_id, const uint8_t* /*data*/,
                          size_t size) {
        std::cout << "[回调] 未知消息: msgID=0x" << std::hex << msg_id
                  << std::dec << ", " << size << " bytes" << std::endl;
    });

    service.on_decode_error([](uint16_t msg_id,
                               const std::string& reason) {
        std::cout << "[回调] 解码错误: msgID=0x" << std::hex << msg_id
                  << std::dec << ", reason=" << reason << std::endl;
    });

    // ── 编码一个 UnsignedInt9 消息 ──
    NewMessage_unsignedInt_9_Result send_msg;
    send_msg.unsignedInt_1byte = 42;
    send_msg.unsignedInt_2byte = 1024;
    send_msg.unsignedInt_4byte = 100000;
    send_msg.unsignedInt_8byte = 9876543210ULL;

    uint8_t buffer[256];
    EncodeResult er = service.encode(send_msg, buffer, sizeof(buffer));

    if (er.ok) {
        std::cout << "编码成功: " << er.bytes_written << " 字节" << std::endl;

        // 用 encode 的输出直接作为 dispatch 的输入（闭环验证）
        DispatchResult dr = service.dispatch(buffer, er.bytes_written);
        std::cout << "dispatch: ok=" << dr.ok
                  << ", msgID=0x" << std::hex << dr.msg_id << std::dec
                  << ", callback=" << dr.callback_invoked
                  << std::endl;
    }

    std::cout << std::endl;

    // =================================================================
    // 场景 2：不依赖回调，直接取结构体
    // =================================================================
    std::cout << "=== 场景 2: 没有注册回调 ===" << std::endl;

    // 编码一个 Float1 消息
    NewMessage_float_1_Result float1_msg;
    float1_msg.float_4byte = 3.14159f;
    float1_msg.float_8byte = 2.718281828;

    er = service.encode(float1_msg, buffer, sizeof(buffer));

    if (er.ok) {
        std::cout << "编码成功: " << er.bytes_written << " 字节" << std::endl;

        // Pull 模式：传入 DecodedMessage 指针
        DecodedMessage decoded;
        DispatchResult dr = service.dispatch(buffer, er.bytes_written,
                                             &decoded);

        if (dr.ok && decoded.is_float1()) {
            std::cout << "[Pull] Float1: "
                      << "4byte=" << decoded.float1.float_4byte
                      << ", 8byte=" << decoded.float1.float_8byte
                      << std::endl;
        }

        // 注意：因为也注册了 float1 回调，所以回调也会被触发
        std::cout << "callback_invoked=" << dr.callback_invoked << std::endl;
    }

    std::cout << std::endl;

    // =================================================================
    // 场景 3：混合模式 — Float4 不注册回调
    // =================================================================
    std::cout << "=== 场景 3: 混合模式（Float4 无回调，纯 Pull） ===" << std::endl;

    // 先清除 Float4 的回调（用 nullptr 覆盖）
    service.on_float4(nullptr);

    NewMessage_float_4_Result float4_msg;
    float4_msg.float_4byte = 1.5f;
    float4_msg.float_8byte = 99.99;

    er = service.encode(float4_msg, buffer, sizeof(buffer));

    if (er.ok) {
        std::cout << "编码成功: " << er.bytes_written << " 字节" << std::endl;

        DecodedMessage decoded;
        DispatchResult dr = service.dispatch(buffer, er.bytes_written,
                                             &decoded);

        if (dr.ok && decoded.is_float4()) {
            std::cout << "[Pull] Float4: "
                      << "4byte=" << decoded.float4.float_4byte
                      << ", 8byte=" << decoded.float4.float_8byte
                      << std::endl;
        }

        std::cout << "callback_invoked=" << dr.callback_invoked
                  << " (预期 0，因为已清除回调)" << std::endl;
    }

    std::cout << std::endl;

    // =================================================================
    // 场景 4：未知消息
    // =================================================================
    std::cout << "=== 场景 4: 未知消息 ===" << std::endl;

    uint8_t unknown_frame[] = { 0xFF, 0xFE, 0x01, 0x02, 0x03 };
    DispatchResult dr = service.dispatch(unknown_frame, sizeof(unknown_frame));
    std::cout << "dispatch: ok=" << dr.ok
              << ", msg=" << (dr.message ? dr.message : "(none)")
              << std::endl;

    return 0;
}
