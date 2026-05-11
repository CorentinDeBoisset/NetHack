#pragma once

#include <exception>
#include <format>
#include <string>
#include <thread>
#include <atomic>

class NHExit : public std::exception
{
    public:
        explicit NHExit(int code) :
            code_(code),
            message_(std::format("The nethack thread has exited with the code {}.", code)) {};

        virtual const char* what() const noexcept override {
            return message_.c_str();
        }

    private:
        int code_;
        std::string message_;
};

class NHGuiTermination : public std::exception
{
    public:
        virtual const char* what() const noexcept override {
            return "The GUI has requested termination of the nethack thread.";
        }
};

// This class is a thread-safe singleton that contains the game thread.
class NHGameInstance
{
    public:
        static NHGameInstance& get_instance() {
            static NHGameInstance instance_;
            return instance_;
        }

        void start_game();
        void notify_end_from_game();
        void wait_game_termination();

        // The copy method and `=` operator are protected from outside use
        NHGameInstance(NHGameInstance const&) = delete;
        void operator=(NHGameInstance const&) = delete;

        std::atomic<bool> exit_requested_from_game{false};

    private:
        // The constructor is private to ensure only one instance exists
        NHGameInstance() {};

        std::thread game_thread;
};
