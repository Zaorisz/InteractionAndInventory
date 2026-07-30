# InteractionAndInventory
Unreal engine containing interaction and inventory logic.

Project based on first person template.

Interaction logic resides within Interaction component, which uses InteractionInterface to interact with objects that implement said interface. \
Player can interact with yellow objects to perform interaction, pickup or turn on light. \
Inventory logic resides within Inventory component, which stores an array of items that character or container stores. \

Both components are added to TestCharacter. \
Interaction Interface is implemented in LightSwitch, TestCharacter, Container and PickUp classes.

### Controls:
WSAD - movement \
Mouse - look \
Left Mouse button - interact \
I - open/close inventory \