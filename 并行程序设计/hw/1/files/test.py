def add_prefix_to_words(input_file, output_file, prefix):
    try:
        with open(input_file, 'r') as file:
            content = file.read()

        words = content.split()
        new_content = ' '.join([prefix + word for word in words])

        with open(output_file, 'w') as file:
            file.write(new_content)

        print(f"Words have been prefixed and written to {output_file}")
    except Exception as e:
        print(f"An error occurred: {e}")

add_prefix_to_words('2.txt', '2.txt', '2')
add_prefix_to_words('3.txt', '3.txt', '3')
add_prefix_to_words('4.txt', '4.txt', '4')
add_prefix_to_words('5.txt', '5.txt', '5')
add_prefix_to_words('6.txt', '6.txt', '6')
add_prefix_to_words('7.txt', '7.txt', '7')
add_prefix_to_words('8.txt', '8.txt', '8')

