#include <systemc.h>
#include <iostream>

/*Module is the setup for a component in the system. It has ports, processes, and internal variables. 
Think of it as a box with inputs and outputs. The constructor is where you set up the processes and connect the ports to signals. 
The processes are the behavior of the module, they define how the module reacts to changes in the inputs. */
SC_MODULE(adder) {
    sc_in<int>  a;
    sc_in<int>  b;
    sc_out<int> c;

    SC_CTOR(adder) {
        SC_METHOD(compute);
        sensitive << a << b;
    }

    void compute() {
        c.write(a.read() + b.read());
    }
};

/*Special module, this is a testbench, where all the top level setup are done. Order does not matter here*/
SC_MODULE(toplevel) {
  
  adder add;
  
  sc_signal<int> in_a;
  sc_signal<int> in_b;
  sc_signal<int> out_c;
  
  	void process() {
      
      in_a.write(0);
      in_b.write(0);

      wait(10, SC_NS);
      std::cout << sc_time_stamp() << " : " << out_c.read() << std::endl;

      in_a.write(1);
      in_b.write(2);

      wait(10, SC_NS);

      std::cout << sc_time_stamp() << " : " << out_c.read() << std::endl;
	}

    
    // : add("Foo") is a C++ initializer list — gives the adder instance the name "Foo" (every SystemC module needs a unique string name)
    SC_CTOR(toplevel) : add("Foo") { 
        //SC_THREAD(process) registers process() as a thread — this allows wait() to be used inside it.
  		SC_THREAD(process);
      
        add.a(in_a);
        add.b(in_b);
        add.c(out_c);
  }
};

int sc_main(int __attribute__((unused)) argc, char __attribute__((unused)) *argv[]) {
  // toplevel top("top") creates the entire system — instantiating toplevel also instantiates everything inside it including the adder.
  toplevel top("top");
  sc_start();
}