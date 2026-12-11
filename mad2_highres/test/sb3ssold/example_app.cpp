#include <torch/script.h> // One-stop header.

#include <iostream>
#include <memory>

int main(int argc, const char* argv[]) {
  std::string model = "../my_module.pt";
  if (argc == 2) {
    model = argv[1];
  }

  torch::jit::script::Module module;
  try {
    // Deserialize the ScriptModule from a file using torch::jit::load().
    module = torch::jit::load(model);

    // Create a vector of inputs.
    std::vector<torch::jit::IValue> inputs;
    inputs.push_back(torch::rand({3}));

    // Execute the model and turn its output into a tensor.
    at::Tensor output = module.forward(inputs).toTensor();
    std::cout << output << "\n";
    //std::cout << output.slice(/*dim=*/0, /*start=*/0, /*end=*/1) << '\n';
  }
  catch (const c10::Error& e) {
    std::cerr << "error loading the model: " << e.msg() << "\n";
    return -1;
  }

  std::cout << "ok\n";
  return EXIT_SUCCESS;
}
