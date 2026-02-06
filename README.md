## How to run the project
1. Make the run script executable:
   ```bash
   chmod +x run.sh
   ```
2. Run the project:
   ```bash
   ./run.sh
   ```

3. Run the project in debug mode:
   ```bash
   ./run.sh true
   ```



## My area
- main.cpp - takes in path of svg file, reads its xml and calls the parser file
- parser.cpp pareses it elegantly (hehe) including edge cases and creates objeects of the said types.
- each type has deafult params if some params are absent in the xml (those params are also the deafult params that xml interprets if they are misisng in the tags)
- if the object has no id than i assign it a random unique hash code 



## TODO
- add lower upper case checks (Circle and circle : both work in xml)