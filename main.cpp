#include<iostream>
#include<fstream>
#include<cstdlib>
#include<ctime>
using namespace std;
void savepgmfile(int**** dataset, int** img_widths, int** img_heights, int num_types, int* type_counts);
void loaddataset( string* &all_paths, string* &all_types, string* &unique_types, int* &type_counts, int &total_images,int &num_types)   //pass by reference
{
    ifstream file("dataset/dataset.txt");
    if(!file)
    {
        cout << "Error opening dataset.txt" << endl;
        return ;
    }
    
    string line;
    total_images = 0;
    while(getline(file, line))
    {
        total_images++;
    }
    file.close();
    
	all_paths = new string[total_images];             //store full path of every image
	all_types = new string[total_images];             //store type name
	unique_types = new string[total_images];          //distinct type names
	type_counts = new int[total_images];              //how many images in one type
	num_types = 0;                                    //how many unique types
   
	ifstream file2("dataset/dataset.txt");
	{
		int index = 0;
		while(getline(file2,line))
		{
			*(all_paths + index ) = line;    
			string type = "";
			for( int i = 0; line[i] !='/'; i++ )
			{
				type+= line[i];                  //storing character by character 
			}
			*(all_types + index ) = type;
			index++;
		}
	}
	file2.close();
	
	string prev = "";
	for( int i = 0; i<total_images; i++ )
	{
		if( *(all_types + i ) != prev )
		{
			*(unique_types + num_types ) = *(all_types + i );
			*(type_counts + num_types ) = 1;
			num_types++;                                     
			prev = *(all_types + i );
		}
		else
		{
			(*(type_counts + num_types - 1))++;    //increment the count of the last type we added
		}
	}
}
void allocateAndLoad(int**** &dataset, string* all_paths, string* all_types, string* unique_types, int* type_counts, int total_images, int num_types, int** &img_widths, int** &img_heights)
{
	dataset = new int***[num_types];
	for( int i = 0; i<num_types; i++ )
	{
		*(dataset + i ) = new int**[ *(type_counts + i) ];
	}
	
	img_widths  = new int*[num_types];
	img_heights = new int*[num_types];
    for( int i = 0; i<num_types; i++ )                   //storing width and height of every image 
    {
    	*(img_widths + i) = new int[*(type_counts + i)];
    	*(img_heights + i) = new int[*(type_counts + i)];
	}
	
	int* img_index = new int[num_types]; 
	for( int i = 0; i<num_types; i++ )
	{
		*(img_index + i ) = 0;    //counter per type 
	}
	int t = 0;   //typeindex
	string prev = "";
	for( int i = 0; i<total_images; i++ )
	{
		if( *(all_types + i ) != prev )
		{
			if( i!=0 )     //increment when its not first image otherwise it will jump to next type
			{
				t++;
			}
			prev = *(all_types + i );
		}
	
	string full_path = "dataset/" + *(all_paths + i);   //opening each single type
	ifstream images(full_path);
	if(!images)
	{
		cout << "Error opening file" << endl;
		continue;
	}
	//reading PGM Header
	string format; 
	int height, width, max_val;
	images >> format;
	images >> width >> height;
	images >> max_val; 
	int idx = *(img_index + t);   //how many images loaded for type t
	*(*(img_widths + t) + idx) = width;      //width for each image per type
    *(*(img_heights + t) + idx) = height;    //height for each image per type
    //allocating pixel storage for this image
	*(*(dataset + t ) + idx) = new int*[height];   
	for( int i = 0; i<height; i++ )
	{
		*(*(*(dataset + t ) + idx) + i ) = new int[width];  
	}
	for( int i = 0; i<height; i++ )
	{
		for( int j = 0; j<width; j++ )
		{
			images >> *(*(*(*(dataset + t) + idx) + i) + j);    //reading pixels value
		}
	}
	images.close();
    (*(img_index + t))++;   //increment type t 
	cout << "Loaded: " << *(all_paths + i) << endl;
    }
    delete[] img_index;
    cout << "All images loaded!" << endl;
}
void displaystats(string* unique_types, int* type_counts, int &num_types, int total_images)
{
	cout<<"Total images: " << total_images << endl;
    cout<<"Total types found: " << num_types << endl;
    for(int i = 0; i < num_types; i++)
    {
        cout<<*(unique_types + i) <<" = " << *(type_counts + i) << " images" << endl;  //images per types
    }
}
void maxAndmin(string* unique_types, int* type_counts, int &num_types)
{
	int max = *( type_counts + 0 );
	int min = *( type_counts + 0 );
	int max_index = 0;
	int min_index = 0;
	for( int i = 0; i < num_types; i++ )
	{
		if( *( type_counts + i ) > max )
		{
			max = *( type_counts + i );
			max_index = i;
		}
		if( *( type_counts + i ) < min )
		{
			min = *( type_counts + i );
			min_index = i;
		}
	}
	cout << "Max: " << *(unique_types + max_index) << " = " << max << " images" << endl;
    cout << "Min: " << *(unique_types + min_index) << " = " << min << " images" << endl;
}
void brightness( int**** dataset, int** img_widths, int** img_heights, int num_types, int* type_counts, int total_images )
{
	int choose;
	cout<<"Enter the augmentation on\n1. Single Image\n2. Percentage augmentation: ";
	while(true)
	{
	    cin >> choose;
	
	    if(choose == 1 || choose == 2)
	        break;
	
	    cout << "Enter 1 or 2: ";
	}
	if( choose == 1)
	{
		int t, idx, brightness_factor;
		while(true)
		{
		    cout << "Enter type index: ";
		    cin >> t;
		    if(t >= 0 && t < num_types)
		    {
		    	break;
			}
		    cout << "Invalid type index! Try again.\n";
		}
		while(true)
		{
		    cout << "Enter image index: ";
		    cin >> idx;
		    if(idx >= 0 && idx < *(type_counts + t))
		    {
		    	 break;
			}
		    cout << "Invalid image index! Try again.\n";
		}
		cout << "Enter brightness factor: ";
		cin >> brightness_factor;
		int height = *(*(img_heights + t) + idx);
		int width  = *(*(img_widths  + t) + idx);
		for( int i = 0; i < height; i++ )
		{
			for( int j = 0; j < width; j++ )
			{
				int pixel = *(*(*(*(dataset + t) + idx) + i) + j);
				pixel+=brightness_factor;
				if( pixel > 255 )
				{
					pixel = 255;
				}
				if( pixel < 0 )
				{
					pixel = 0;
				}
				*(*(*(*(dataset + t) + idx) + i) + j) = pixel;
			}
		}	
	}
	else if( choose == 2 )
	{
		int percent,  brightness_factor;
        cout << "Enter percentage: "; 
		while(true)
		{
		    cout << "Enter percentage: ";
		    cin >> percent;
		
		    if(percent >= 1 && percent <= 100)
		        break;
		
		    cout << "Percentage must be between 1 and 100.\n";
		}
        int total_to_augment = (total_images * percent) / 100;
        if(total_to_augment == 0)
        {
        	total_to_augment = 1;
		}
        cout << "Enter brightness factor: ";
		cin >> brightness_factor;
		for( int count = 0; count < total_to_augment; count++ )
		{
			int t, idx;
			t = rand() % num_types;
			idx = rand() % (*(type_counts + t));
			int height = *(*(img_heights + t) + idx);
			int width  = *(*(img_widths  + t) + idx);
			for( int i = 0; i < height; i++ )
			{
				for( int j = 0; j < width; j++ )
				{
					int pixel = *(*(*(*(dataset + t) + idx) + i) + j);
					pixel+=brightness_factor;
					if( pixel > 255 )
					{
						pixel = 255;
					}
					if( pixel < 0 )
					{
						pixel = 0;
					}
					*(*(*(*(dataset + t) + idx) + i) + j) = pixel;
				}
			}
			cout << count+1 <<" Brightness on type " << t << " img " << idx << endl;
			savepgmfile(dataset, img_widths, img_heights, num_types, type_counts );	
		}
	}
	cout << "Augmentation done!" << endl;
	savepgmfile(dataset, img_widths, img_heights, num_types, type_counts );
}
void noiseinjection( int**** dataset, int** img_widths, int** img_heights, int num_types, int* type_counts, int total_images )
{
	int mode;
	cout<<"Enter the augmentation on\n1. Single Image\n2. Percentage augmentation: ";
	while(true)
	{
	    cin >> mode;
	
	    if(mode == 1 || mode == 2)
	        break;
	
	    cout << "Enter 1 or 2: ";
	}
	if( mode == 1 )
	{
		int t, idx;
		while(true)
		{
		    cout << "Enter type index: ";
		    cin >> t;
		    if(t >= 0 && t < num_types)
		    {
		    	break;
			}
		    cout << "Invalid type index! Try again.\n";
		}
		while(true)
		{
		    cout << "Enter image index: ";
		    cin >> idx;
		    if(idx >= 0 && idx < *(type_counts + t))
		    {
		    	 break;
			}
		    cout << "Invalid image index! Try again.\n";
		}
		int height = *(*(img_heights + t) + idx);
		int width  = *(*(img_widths  + t) + idx);
		for( int i = 0; i < height; i++ )
		{
			for( int j = 0; j < width; j++ )
			{
				int noise = (rand() % (20 - (-20) + 1)) + (-20);
				int pixel = *(*(*(*(dataset + t) + idx) + i) + j);
				pixel+=noise;
				if( pixel > 255 )
				{
					pixel = 255;
				}
				if( pixel < 0 )
				{
					pixel = 0;
				}
				*(*(*(*(dataset + t) + idx) + i) + j) = pixel;
			}
		}
		cout << "Noise is generated successfully!" << endl;
	}
	else if( mode == 2 )
	{
		int percent;
        cout << "Enter percentage: "; 
		while(true)
		{
		    cout << "Enter percentage: ";
		    cin >> percent;
		
		    if(percent >= 1 && percent <= 100)
		        break;
		
		    cout << "Percentage must be between 1 and 100.\n";
		}
        int total_to_augment = (total_images * percent) / 100;
        if(total_to_augment == 0)
        {
        	total_to_augment = 1;
		}
        for( int count = 0; count<total_to_augment; count++ )
        {
        	int t, idx;
			t = rand() % num_types;
			idx = rand() % (*(type_counts + t)); 
			int height = *(*(img_heights + t) + idx);
			int width  = *(*(img_widths  + t) + idx);
			for( int i = 0; i < height; i++ )
			{
				for( int j = 0; j < width; j++ )
				{
					int noise = (rand() % (20 - (-20) + 1)) + (-20);
					int pixel = *(*(*(*(dataset + t) + idx) + i) + j);
					pixel+=noise;
					if( pixel > 255 )
					{
						pixel = 255;
					}
					if( pixel < 0 )
					{
						pixel = 0;
					}
					*(*(*(*(dataset + t) + idx) + i) + j) = pixel;
				}
			}
			cout << count+1 << " Noise on type " << t << " img " << idx << endl;
			savepgmfile(dataset, img_widths, img_heights, num_types, type_counts );
        }
	}
	cout<<"Augmentation done!" << endl;
	savepgmfile(dataset, img_widths, img_heights, num_types, type_counts );
}
void flipping( int**** dataset, int** img_widths, int** img_heights, int num_types, int* type_counts )
{
	int t, idx;
	while(true)
	{
		cout << "Enter type index: ";
	    cin >> t;
	    if(t >= 0 && t < num_types)
	    {
		   	break;
		}
	    cout << "Invalid type index! Try again.\n";
	}
	while(true)
	{
	    cout << "Enter image index: ";
        cin >> idx;
	    if(idx >= 0 && idx < *(type_counts + t))
	    { 
			break;
		}
		    cout << "Invalid image index! Try again.\n";
	}
	int height = *(*(img_heights + t) + idx);
	int width  = *(*(img_widths  + t) + idx);
	int choice;
	cout<<"Enter the choice\n1. Horizontal \n2. Vertical: ";
	while(true)
	{
	    cin >> choice;
	
	    if(choice == 1 || choice == 2)
	        break;
	
	    cout << "Enter 1 or 2: ";
	}
	if( choice == 1 )
	{
		for( int i = 0; i < height; i++ )
		{
			for( int j = 0; j < width/2; j++ )
			{
				int temp = *(*(*(*(dataset + t) + idx) + i) + j);
				*(*(*(*(dataset + t) + idx) + i) + j) = *(*(*(*(dataset + t) + idx) + i) + width-1-j);
				*(*(*(*(dataset + t) + idx) + i) + width-1-j) = temp;
			}
		}
		savepgmfile(dataset, img_widths, img_heights, num_types, type_counts );
	}
	else if ( choice == 2 )
	{
		for( int j = 0; j < width; j++ )
		{
			for( int i = 0; i < height/2; i++ )
			{
				int temp = *(*(*(*(dataset + t) + idx) + i) + j);
				*(*(*(*(dataset + t) + idx) + i) + j) = *(*(*(*(dataset + t) + idx) + height-1-i) + j);
				*(*(*(*(dataset + t) + idx) + height-1-i) + j) = temp;
			}	
		}
		savepgmfile(dataset, img_widths, img_heights, num_types, type_counts );		
	}
}
void rotation( int**** dataset, int** img_widths, int** img_heights, int num_types, int* type_counts, int total_images )
{
	int mode;
	cout<<"Enter the augmentation on\n1. Single Image\n2. Percentage augmentation: ";
	while(true)
	{
	    cin >> mode;
	
	    if(mode == 1 || mode == 2)
	        break;
	
	    cout << "Enter 1 or 2: ";
	}
	if( mode == 1 )
	{
		int t, idx;
		while(true)
		{
		    cout << "Enter type index: ";
		    cin >> t;
		    if(t >= 0 && t < num_types)
		    {
		    	break;
			}
		    cout << "Invalid type index! Try again.\n";
		}
		while(true)
		{
		    cout << "Enter image index: ";
		    cin >> idx;
		    if(idx >= 0 && idx < *(type_counts + t))
		    {
		    	 break;
			}
		    cout << "Invalid image index! Try again.\n";
		}
		int angle;
		cout<<"Enter the angle for rotation ( 90, 180, 270 ): ";
		while(true)
		{
		    cin >> angle;
		
		    if(angle == 90 || angle == 180 || angle == 270)
		        break;
		
		    cout << "Enter 90, 180 or 270: ";
		}
		char direction;
		cout<<"Enter the direction ( C for clockwise & A for anticlockwise ): ";
		while(true)
		{
		    cin >> direction;
		
		    if(direction == 'C' || direction == 'c' ||
		       direction == 'A' || direction == 'a')
		        break;
		
		    cout << "Enter C or A: ";
		}
		int times;
		if( direction == 'C' || direction == 'c')
		{
			times = angle/90;          // 90 = 1 times , 180 = 2 times , 270 = 3 times rotation
		}
		else if( direction == 'A' || direction == 'a')
		{
			times = (360 - angle)/90;  // 90 = 3 times , 180 = 2 times, 270 = 1 times rotation
		}
		for( int r = 0; r<times; r++ )
		{
			int old_height = *(*(img_heights + t) + idx);
			int old_width =  *(*(img_widths  + t) + idx);
			int new_height = old_width;                     // dimensions swap after rotation
			int new_width = old_height;
			int** rotated = new int*[new_height];           //creating new array according to swapped dimensions
			for( int i = 0; i<new_height; i++ )
			{
				*(rotated+i) = new int[new_width];
			}
			for( int i = 0; i<old_height; i++ )
			{
				for( int j = 0; j<old_width; j++ )
				{	
					*(*(rotated + j) + (old_height - i - 1)) = *(*(*(*(dataset + t) + idx) + i) + j);   //column becomes row, row becomes column
				}
			}
			for( int i = 0; i<new_height; i++ )
			{
				delete[] *(*(*(dataset + t) + idx) + i);
			}
			delete[] *(*(dataset + t) + idx);
			*(*(dataset + t) + idx) = rotated;
			// update stored dimensions to new values
			*(*(img_heights + t) + idx) = new_height; 
			*(*(img_widths  + t) + idx) = new_width;
		}
		cout << "Rotation completed!" << endl;	
	}
	else if( mode == 2 )
	{
		int percent;
        cout << "Enter percentage: "; 
		while(true)
		{
		    cin >> percent;
		
		    if(percent >= 1 && percent <= 100)
		        break;
		
		    cout << "Percentage must be between 1 and 100: ";
		}
        int total_to_augment = (total_images * percent) / 100;
        if(total_to_augment == 0)
        {
        	total_to_augment = 1;
		}
        int angle;
		cout<<"Enter the angle for rotation ( 90, 180, 270 ): ";
		cin>> angle;
		char direction;
		cout<<"Enter the direction ( C for clockwise & A for anticlockwise ): ";
		cin>> direction;
        for( int count = 0; count < total_to_augment; count++ )
        {
        	int t, idx;
			t = rand() % num_types;
			idx = rand() % (*(type_counts + t));
			int times;
			if( direction == 'C' || direction == 'c')
			{
				times = angle/90;          // 90 = 1 times , 180 = 2 times , 270 = 3 times rotation
			}
			else if( direction == 'A' || direction == 'a')
			{
				times = (360 - angle)/90;  // 90 = 3 times , 180 = 2 times, 270 = 1 times rotation
			}
			for( int r = 0; r<times; r++ )
			{
				int old_height = *(*(img_heights + t) + idx);
				int old_width =  *(*(img_widths  + t) + idx);
				int new_height = old_width;
				int new_width = old_height;
				int** rotated = new int*[new_height];
				for( int i = 0; i<new_height; i++ )
				{
					*(rotated+i) = new int[new_width];
				}
				for( int i = 0; i<old_height; i++ )
				{
					for( int j = 0; j<old_width; j++ )
					{	
						*(*(rotated + j) + (old_height - i - 1)) = *(*(*(*(dataset + t) + idx) + i) + j);
					}
				}
				for( int i = 0; i<new_height; i++ )
				{
					delete[] *(*(*(dataset + t) + idx) + i);
				}
				delete[] *(*(dataset + t) + idx);
				*(*(dataset + t) + idx) = rotated;
				*(*(img_heights + t) + idx) = new_height;
				*(*(img_widths  + t) + idx) = new_width;
				cout << count+1 << " Rotation on type " << t << " img " << idx << endl;
			}
			cout << "Augmentation done!" << endl;
		}	
	}
	savepgmfile(dataset, img_widths, img_heights, num_types, type_counts );
}
void normalization( int**** dataset, int** img_widths, int** img_heights, int num_types, int* type_counts )  //converting into 0 to 1
{
	int choice;
	cout<<"Enter the choice of normalization:\n1. Single Image\n2. Entire type;";
	while(true)
	{
	    cin >> choice;
	
	    if(choice == 1 || choice == 2)
	        break;
	
	    cout << "Enter 1 or 2: ";
	}
	int t;
	while(true)
	{
		cout << "Enter type index: ";
		cin >> t;
	    if(t >= 0 && t < num_types)
	    {
		   	break;
		}
	    cout << "Invalid type index! Try again.\n";
	}
	int start_idx = 0;                   //first image
	int end_idx = *(type_counts + t);   //total count of image in that type
	if(choice == 1)
	{
		cout<<"Enter the image index: ";
		cin>> start_idx;    
		end_idx = start_idx + 1; 
	}
	for( int idx = start_idx; idx<end_idx; idx++ )
	{
		int height = *(*(img_heights + t) + idx);
		int width  = *(*(img_widths  + t) + idx);
		int xmax = *(*(*(*(dataset + t) + idx) + 0) + 0);
		int xmin = *(*(*(*(dataset + t) + idx) + 0) + 0);
		for( int i = 0; i < height; i++ )
		{
			for( int j = 0; j < width; j++ )
			{
				int x = *(*(*(*(dataset + t) + idx) + i) + j);
				if( x > xmax )
				{
					xmax = x;
				}
				if( x < xmin )
				{
					xmin = x;
				}
			}
		}
		//creating normalized array
		double** normalized = new double*[height];
		for( int i = 0; i < height; i++ )
		{
			*(normalized + i) = new double[width];
			for( int j = 0; j < width; j++ )
			{
				int x = *(*(*(*(dataset + t) + idx) + i) + j);
				*(*(normalized + i) + j)  = (double)( x - xmin ) / ( xmax - xmin );    //applying formula
				cout << *(*(normalized + i) + j) << " ";
			}
			cout<<endl;
		}
		for(int i = 0; i < height; i++)
		{
			delete[] *(normalized + i);	
		}
		delete[] normalized;
	}
	savepgmfile(dataset, img_widths, img_heights, num_types, type_counts );
}
void savepgmfile(int**** dataset, int** img_widths, int** img_heights, int num_types, int* type_counts )
{
	int t, idx;
	while(true)
	{
		cout << "Enter type index: ";
		cin >> t;
		if(t >= 0 && t < num_types)
	    {
		    break;
		}
		cout << "Invalid type index! Try again.\n";
	}
	while(true)
	{
		cout << "Enter image index: ";
		cin >> idx;
		if(idx >= 0 && idx < *(type_counts + t))
		{
		    break;
		}
		cout << "Invalid image index! Try again.\n";
	}
	string filename;
	cout << "Enter filename to save (e.g: image1.pgm): ";
	cin >> filename;
	string full_path = "dataset/" + filename;
	ofstream images(full_path);
	if(!images)
	{
		cout << "Error opening file" << endl;
	}
	int height = *(*(img_heights + t) + idx);
	int width  = *(*(img_widths  + t) + idx);	
	images << "P2"<< endl;
	images << width << " " << height<< endl;
	images << "255" << endl;
	for( int i = 0; i<height; i++ )
	{
		for( int j = 0; j<width; j++ )
		{
			images << *(*(*(*(dataset + t) + idx) + i) + j)<<" ";
		}
	}
	images.close();
}
void addimage( int**** dataset, int** img_widths, int** img_heights, string* unique_types, int* type_counts, int &total_images, int num_types, string* &all_paths, string* &all_types)
{
	for(int i = 0; i < num_types; i++)
	{
    	cout << i << " = " << *(unique_types + i) << endl;
	}
	int t;
	while(true)
	{
		cout << "Enter type index: ";
	    cin >> t;
	    if(t >= 0 && t < num_types)
	    {
	     	break;
		}
		cout << "Invalid type index! Try again.\n";
	}
	if(t < 0 || t >= num_types)
    {
        cout << "Invalid type!" << endl;
        return;
    }
	int width = (rand() % (100 - 0 + 1) + 0);    //assumption , checked on google for pixels 
	int height = (rand() % (100 - 0 + 1) + 0);
	string filename = *(unique_types + t) + "_new.pgm";
	string full_path = "dataset/" + *(unique_types + t) + "/" + filename;
	ofstream file(full_path);
	file << "P2" << endl;
	file << width << " " << height << endl;
	file << 255 << endl;
	for( int i = 0; i<height; i++ )
	{
		for( int j = 0; j<width; j++ )
		{
			int pixel;                                           //creating pixels based on type
			if( t == 0 )
			{
				pixel = (rand() % (80 - 0 + 1) + 0);
			}
			else if( t == 1 )
			{
				int coin = rand() % 2;  
				if(coin == 0)
				{
    				pixel = (rand() % (50 - 0 + 1) + 0);    
				}
				else
				{
    				pixel = (rand() % (255 - 200 + 1) + 200);
				}
			}
			else if( t == 2 )
			{
				pixel = (rand() % (180 - 81 + 1) + 81);
			}
			else if( t == 3 )
			{
				pixel = (rand() % (255 - 0 + 1) + 0);
			}		
			else
			{
				cout<<"Invalid type!" << endl;
			}
			file << pixel << " "; 
		}
		file << endl; 
	}
	file.close();
	ofstream txt("dataset/dataset.txt", ios::app);  // ios::app means add to end
	txt << *(unique_types + t) << "/" << filename << endl;
	txt.close();
	total_images++;
	*(type_counts + t) = *(type_counts + t) + 1;
}
void deleteimage( string* &all_paths, string* &all_types, int* &type_counts, int &total_images, int num_types, string* unique_types )
{
	int t, idx;
	while(true)
	{
		cout << "Enter type index: ";
		cin >> t;
	    if(t >= 0 && t < num_types)
	    {
		   	break;
		}
	    cout << "Invalid type index! Try again.\n";
	}
	while(true)
	{
	    cout << "Enter image index: ";
	    cin >> idx;
	    if(idx >= 0 && idx < *(type_counts + t))
	    {
	    	break;
		}
		cout << "Invalid image index! Try again.\n";
	}
	int count = 0;
	int target = -1;
	for( int i = 0; i<total_images; i++ )
	{
		if( *(all_types + i) == *(unique_types + t) )
		{
			if( count == idx )
			{
				target = i;
            	break;	
			}
			count++;	
		}
	}
	if(target == -1)
    {
        cout << "Image not found!" << endl;
        return;
    }
    //creating smaller arrays
	string* new_path = new string[total_images-1];
	string* new_type = new string[total_images-1];
	//copying everything except target, these will hold everything except the deleted image
	int j = 0;
	for( int i = 0; i<total_images; i++ )
	{
		if( i == target )
		{
			continue;
		}
		*(new_path + j) = *(all_paths + i);
		*(new_type + j) = *(all_types + i);
		j++;
	}
	//replacing old arrays with new
	delete[] all_paths;
	delete[] all_types;
	all_paths = new_path;
	all_types = new_type;
	total_images--;
	(*(type_counts + t))--;    //updating counts
	ofstream txt("dataset/dataset.txt");                      //rewriting dataset.txt
    for(int i = 0; i < total_images; i++)
    {
        txt << *(all_paths + i) << endl;
    }
    txt.close();
	cout << "Image deleted!" << endl;
}
int main()
{
	srand(time(0));
	string* all_paths = nullptr;
	string* all_types = nullptr;
	string* unique_types = nullptr;
	int* type_counts = nullptr;
	int total_images = 0;
	int num_types = 0;
	int**** dataset = nullptr;
	int** img_widths  = nullptr;
	int** img_heights = nullptr;
	
	loaddataset(all_paths, all_types, unique_types, type_counts, total_images, num_types);
	allocateAndLoad(dataset, all_paths, all_types, unique_types, type_counts, total_images, num_types, img_widths, img_heights);
	int choice;
	do
	{
		system("cls");
    	cout << "=====================================\n";
		cout << "      PGM IMAGE DATASET SYSTEM\n";
		cout << "=====================================\n";
		cout << "1. Display Statistics\n";
		cout << "2. Min / Max Analysis\n";
		cout << "3. Brightness Adjustment\n";
		cout << "4. Noise Injection\n";
		cout << "5. Flip Image\n";
		cout << "6. Rotate Image\n";
		cout << "7. Normalize Image\n";
		cout << "8. Save PGM File\n";
		cout << "9. Add Image\n";
		cout << "10. Delete Image\n";
		cout << "11. Exit\n";
		cout << "=====================================\n";
    	while(true)
	{
	    cout << "Enter your choice: ";
	    cin >> choice;
	    if(choice >= 1 && choice <= 11)
	    {
	        break;
	    }
		 cout << "Invalid choice! Please enter a number between 1 and 11.\n";
	}
    	switch(choice)
    	{
        	case 1:
			{
				displaystats(unique_types, type_counts, num_types, total_images);	
				break;
			} 
        	case 2: 
        	{
        		maxAndmin(unique_types, type_counts, num_types);
        		break;
			}
        	case 3:
        	{
        		brightness( dataset, img_widths, img_heights, num_types, type_counts, total_images );
        		break;
			}
        	case 4: 
        	{
        		noiseinjection( dataset, img_widths, img_heights, num_types, type_counts, total_images );
        		break;
			}
        	case 5: 
        	{
        		flipping( dataset, img_widths, img_heights, num_types, type_counts );
        		break;
			}
        	case 6: 
        	{
        		rotation ( dataset, img_widths, img_heights, num_types, type_counts, total_images );
        		break;
			}
        	case 7: 
        	{
        		normalization( dataset, img_widths, img_heights, num_types, type_counts );
        		break;
			}
        	case 8: 
        	{
        		savepgmfile(dataset, img_widths, img_heights, num_types, type_counts );
        		break;
			}
			case 9:
			{
				addimage(dataset, img_widths, img_heights, unique_types, type_counts, total_images, num_types, all_paths, all_types);
				break;	
			}
			case 10:
			{
				deleteimage(all_paths, all_types, type_counts, total_images, num_types, unique_types );
				break;
			}
        	case 11: 
        	{
        		cout << "Thank you for using the PGM Image Dataset System." << endl;
        		return 0;
			}
        	default: 
        	{
        		cout << "Invalid choice!" << endl;
			}
    	}
    	cout << "\nPress Enter to continue...";
    	cin.ignore();
    	cin.get();
	}while(true);
	
    for(int i = 0; i < num_types; i++)
	{
    	for(int j = 0; j < *(type_counts + i); j++)
    	{
        	int height = *(*(img_heights + i) + j);
        	for(int k = 0; k < height; k++)
        	{
            	delete[] *(*(*(dataset + i) + j) + k);
        	}
        	delete[] *(*(dataset + i) + j);
    	}
    	delete[] *(dataset + i);
	}
	delete[] dataset;
	for(int i = 0; i < num_types; i++) 
	{
        delete[] *(img_widths + i);
        delete[] *(img_heights + i);
    }
    delete[] img_widths;
    delete[] img_heights;
    delete[] all_paths;
    delete[] all_types;
    delete[] unique_types;
    delete[] type_counts;
    return 0;
}