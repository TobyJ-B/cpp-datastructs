#include "array.h"
#include <cstring>
#include <iostream>


int main(){
	Array<int, 5> data;
	memset(&data, 0, data.Size() * sizeof(int));

	for(int i = 0; i < 5; i++){
		data[i] = i+1;
	}

	for(size_t i = 0; i < data.Size(); i++){
		std::cout << data[i] << std::endl;
	}

	return 0;
}
