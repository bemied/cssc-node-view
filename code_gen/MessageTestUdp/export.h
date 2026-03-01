#ifndef PROTOCOL_CONVERT_EXPORT_H
#define PROTOCOL_CONVERT_EXPORT_H

#if defined(_WIN32) || defined(_WIN64)
    #ifdef PROTOCOL_CONVERT_BUILDING
        #define PROTOCOL_CONVERT_API __declspec(dllexport)
    #else
        #define PROTOCOL_CONVERT_API __declspec(dllimport)
    #endif
#elif defined(__GNUC__) || defined(__clang__)
    #define PROTOCOL_CONVERT_API __attribute__((visibility("default")))
#else
    #define PROTOCOL_CONVERT_API
#endif

#endif // PROTOCOL_CONVERT_EXPORT_H
