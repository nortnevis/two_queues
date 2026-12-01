#include <consumer.hpp>

void complete_request(Request *req) {
    if (req->task.coro_handle) {
        std::print("Resuming coro. tId: {}\n", std::this_thread::get_id());
        req->task.coro_handle.resume();
    } else {
        throw std::runtime_error("Coro handle is destroyed before having chance to resume it.");
    }
}

int main(int argc, char *argv[]) {
    try {
        std::cout << "Start" << std::endl;
        Consumer consumer;
        std::string cmd;
        // std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        while (true) {
            std::cout << "\nEnter 'q' or 'quit' to finish the program" << std::endl;
            std::cout << "Enter command in format: <seconds_to_aio_wait> <some_text>" << std::endl;
            std::getline(std::cin, cmd);
            if (cmd == "q" or cmd == "quit") {
                break;
            }
            if (cmd.empty()) [[unlikely]] {
                continue;
            }

            std::string_view view = cmd;
            size_t pos = view.find_first_of(" ");
            if (pos == 0) {
                pos = view.find_first_of(" ");
            }
            if (pos == std::string::npos) {
                std::cout << "Invalid command, retry." << std::endl;
                continue;
            }
            int seconds;
            auto fc_result = std::from_chars(view.data(), view.data() + pos + 1, seconds);
            if (fc_result.ec != std::errc()) {
                std::cout << "Error, while parsing seconds. Errc: " << (int)fc_result.ec << std::endl;
                continue;
            }
            std::chrono::duration<int> duration{std::chrono::seconds{5}};

            auto payload = view.substr(pos);

            std::print("Creating request. tId: {}\n", std::this_thread::get_id());
            auto req = consumer.create_request();

            // Simple processing...
            memcpy(req->buffer, payload.data(), std::min(req->buffer_size, payload.size()));
            complete_request(req);
        }
    } catch (const std::exception &e) {
        std::cout << "Error: " << e.what() << std::endl;
    } catch (...) {
        std::cout << "Unknown error occured" << std::endl;
    }
    std::cout << "Finish" << std::endl;
    return EXIT_SUCCESS;
}